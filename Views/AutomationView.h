#pragma once
#include "BaseView.h"
#include "../Controllers/AutomationController.h"
#include "../Utilities/GitQuery.h"
#include <mutex>
#include <thread>

class AutomationView : public BaseView {
public:
    void Render() override {
        // ---- Refresh live git state every ~2 seconds ----------------------
        m_frame_counter++;
        if (m_frame_counter % 120 == 1) RefreshGitState();

        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "Automation Engine");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 20));
        ImGui::SetCursorPosX(40);
        ImGui::BeginGroup();

        // ------------------------------------------------------------------
        // CONTROL PANEL
        // ------------------------------------------------------------------
        RenderControlPanel();

        ImGui::Dummy(ImVec2(0, 12));

        // ------------------------------------------------------------------
        // LIVE STATUS BAR
        // ------------------------------------------------------------------
        ImGui::BeginChild("StatusBar", ImVec2(ImGui::GetContentRegionAvail().x - 40, 38), true);
        ImGui::TextDisabled("Repo:");      ImGui::SameLine();
        ImGui::TextColored(ImVec4(0,0.85f,1,1), "%s", g_state.current_repo.c_str());
        ImGui::SameLine(0, 20);
        ImGui::TextDisabled("Branch:");   ImGui::SameLine();
        ImGui::TextColored(ImVec4(0,0.85f,1,1), "%s",
            g_state.current_branch.empty() ? "N/A" : g_state.current_branch.c_str());
        ImGui::SameLine(0, 20);
        ImGui::TextDisabled("Last sync:"); ImGui::SameLine();
        ImGui::Text("%s", g_state.last_fetched.c_str());
        ImGui::SameLine(0, 20);
        ImGui::TextDisabled("Pending changes:");
        ImGui::SameLine();
        ImGui::Text("%d file(s)", m_pending_count);
        ImGui::EndChild();

        ImGui::Dummy(ImVec2(0, 8));

        // ------------------------------------------------------------------
        // TERMINAL LOG (scrolling, colour-coded by prefix)
        // ------------------------------------------------------------------
        ImGui::TextDisabled("-- SYSTEM LOG --");
        ImGui::BeginChild("Terminal",
            ImVec2(ImGui::GetContentRegionAvail().x - 40, ImGui::GetContentRegionAvail().y - 90),
            true);
        {
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            RenderColoredLog(g_state.console_logs);
        }
        if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
            ImGui::SetScrollHereY(1.0f);
        ImGui::EndChild();

        // ------------------------------------------------------------------
        // INTERACTIVE CLI INPUT
        // ------------------------------------------------------------------
        static char cmd_buf[512] = "";
        float btn_width = 110.0f;
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 40 - btn_width - 8);
        bool enter = ImGui::InputTextWithHint("##cli",
            "Run any git or system command (e.g.  git status)...",
            cmd_buf, 512, ImGuiInputTextFlags_EnterReturnsTrue);
        ImGui::SameLine();
        if ((ImGui::Button("Execute", ImVec2(btn_width, 0)) || enter) && strlen(cmd_buf) > 0) {
            ExecuteCLI(cmd_buf);
            cmd_buf[0] = '\0';
        }

        ImGui::EndGroup();
    }

private:
    int  m_frame_counter = 0;
    int  m_pending_count = 0;

    // ---- Refresh live git status ------------------------------------------
    void RefreshGitState() {
        if (!GitQuery::IsGitRepo()) return;
        std::string branch = GitQuery::CurrentBranch();
        std::string repo   = GitQuery::CurrentRepoName();
        if (!branch.empty()) g_state.current_branch = branch;
        if (!repo.empty())   g_state.current_repo   = repo;
        m_pending_count = GitQuery::UncommittedCount();
    }

    // ---- Control panel buttons -------------------------------------------
    void RenderControlPanel() {
        bool running = g_state.automation_running;
        ImGui::BeginChild("CtrlPanel", ImVec2(ImGui::GetContentRegionAvail().x - 40, 72), true);
        ImGui::Columns(3, "ctrl_cols", false);

        // START / STOP
        if (running) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.80f, 0.10f, 0.10f, 1.0f));
            if (ImGui::Button("STOP AUTOMATION", ImVec2(-1, 50)))
                AutomationController::StopAutomation();
            ImGui::PopStyleColor();
        } else {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.00f, 0.65f, 0.35f, 1.0f));
            if (ImGui::Button("START AUTOMATION", ImVec2(-1, 50)))
                AutomationController::StartAutomation();
            ImGui::PopStyleColor();
        }

        ImGui::NextColumn();
        ImGui::SetCursorPosY(ImGui::GetCursorPosY() + 10);
        ImGui::Text("Status: %s", running ? "RUNNING" : "IDLE");

        ImGui::NextColumn();
        if (ImGui::Button("Clear Log", ImVec2(-1, 50))) {
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            g_state.console_logs.clear();
        }

        ImGui::Columns(1);
        ImGui::EndChild();
    }

    // ---- Execute CLI command and stream output into log ------------------
    void ExecuteCLI(const char* cmd) {
        std::string command = cmd;
        {
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            g_state.console_logs += "> " + command + "\n";
        }
        std::thread([command]() {
            std::string out = GitQuery::ExecuteCapture(command);
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            g_state.console_logs += out.empty() ? "[done]\n" : out;
            // Refresh branch after any git command
            std::string b = GitQuery::CurrentBranch();
            if (!b.empty()) g_state.current_branch = b;
        }).detach();
    }

    // ---- Colour-coded log renderer (no allocation per line) --------------
    void RenderColoredLog(const std::string& log) {
        const char* p   = log.c_str();
        const char* end = p + log.size();
        while (p < end) {
            const char* nl = strchr(p, '\n');
            if (!nl) nl = end;
            std::string line(p, nl);
            if      (line.rfind("[ERROR]", 0) == 0) ImGui::TextColored(ImVec4(1,0.35f,0.35f,1), "%s", line.c_str());
            else if (line.rfind("[INFO]",  0) == 0) ImGui::TextColored(ImVec4(0.6f,0.6f,1.0f,1), "%s", line.c_str());
            else if (line.rfind(">",       0) == 0) ImGui::TextColored(ImVec4(0.9f,0.9f,0.0f,1), "%s", line.c_str());
            else                                     ImGui::TextColored(ImVec4(0.0f,1.0f,0.4f,1), "%s", line.c_str());
            p = (nl < end) ? nl + 1 : end;
        }
    }
};
