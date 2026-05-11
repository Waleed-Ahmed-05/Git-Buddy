#pragma once
#include "BaseView.h"
#include "../Utilities/Settings.h"
#include "../Utilities/FileUtil.h"
#include "../Utilities/GitQuery.h"
#include "../Utilities/SystemHealthCheck.h"
#include <thread>

class SettingsView : public BaseView {
public:
    void Render() override {
        // ---- Refresh live git data ~every 2 seconds -------------------------
        m_frame_counter++;
        if (m_frame_counter % 120 == 1 || m_frame_counter == 1 || g_state.force_branch_refresh) {
            m_branches   = GitQuery::AllBranches();
            m_cur_branch = GitQuery::CurrentBranch();
            g_state.force_branch_refresh = false;

            // Auto-select current branch if settings have no branch set yet
            if (!m_cur_branch.empty()) {
                if (g_state.settings.push_branch.empty())
                    g_state.settings.push_branch = m_cur_branch;
                if (g_state.settings.pull_branch.empty())
                    g_state.settings.pull_branch = m_cur_branch;
            } else if (!m_branches.empty()) {
                // If no current branch (e.g. fresh repo), pick the first available one
                if (g_state.settings.push_branch.empty())
                    g_state.settings.push_branch = m_branches[0];
                if (g_state.settings.pull_branch.empty())
                    g_state.settings.pull_branch = m_branches[0];
            }
        }

        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "System Preferences");
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);
        ImGui::BeginGroup();

        AppSettings& s = g_state.settings;
        bool changed = false;

        // =====================================================================
        // SECTION 1 – CORE AUTOMATION
        // =====================================================================
        RenderHeader("Core Automation");

        if (ImGui::Checkbox("Enable Background Auto-Push", &s.auto_push_enabled)) {
            changed = true;
            g_state.SetToast(s.auto_push_enabled ? "Auto-Push ON" : "Auto-Push OFF");
        }

        if (s.auto_push_enabled) {
            ImGui::Indent(30);

            // Delay spinner
            ImGui::SetNextItemWidth(100);
            if (ImGui::InputInt("##pushdelay", &s.auto_push_delay)) {
                if (s.auto_push_delay < 1) s.auto_push_delay = 1;
                changed = true;
            }
            ImGui::SameLine(); ImGui::TextDisabled("minutes between pushes");

            // Live branch dropdown — defaults to current checkout branch
            ImGui::Text("Push Target Branch:");
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0.45f,0.45f,0.45f,1), "(current: %s)",
                m_cur_branch.empty() ? "N/A" : m_cur_branch.c_str());
            ImGui::SetNextItemWidth(300);
            std::string preview = s.push_branch.empty() ? "-- pick a branch --" : s.push_branch;
            if (ImGui::BeginCombo("##pushbranch", preview.c_str())) {
                if (m_branches.empty()) m_branches = GitQuery::AllBranches();
                for (auto& b : m_branches) {
                    bool isCurrent = (b == m_cur_branch);
                    bool sel = (s.push_branch == b);
                    // Label: mark the active checkout branch with a star
                    std::string label = isCurrent ? ("* " + b + "  [checked out]") : ("  " + b);
                    if (isCurrent)
                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.9f, 1.0f, 1.0f));
                    if (ImGui::Selectable(label.c_str(), sel)) {
                        s.push_branch = b;
                        changed = true;
                        // ---- Switch working branch to selected one ----
                        if (!isCurrent) {
                            auto result = GitQuery::CheckoutBranch(b);
                            if (result.first) {
                                m_cur_branch = GitQuery::CurrentBranch();
                                g_state.current_branch = m_cur_branch;
                                g_state.SetToast("Switched to branch: " + b);
                            } else {
                                g_state.SetToast("Checkout Failed!");
                                g_state.show_error_popup = true;
                                g_state.error_popup_message = "Git Error:\n" + result.second;
                            }
                        }
                    }
                    if (isCurrent) ImGui::PopStyleColor();
                    if (sel) ImGui::SetItemDefaultFocus();
                }
                ImGui::Separator();
                if (ImGui::Selectable("  [Refresh list]")) {
                    m_branches   = GitQuery::AllBranches();
                    m_cur_branch = GitQuery::CurrentBranch();
                }
                ImGui::EndCombo();
            }
            if (s.push_branch.empty())
                ImGui::TextColored(ImVec4(1,0.4f,0.4f,1), "  No branch selected — automation will not start.");
            ImGui::Unindent(30);
        }

        ImGui::Dummy(ImVec2(0, 10));

        if (ImGui::Checkbox("Enable Background Auto-Pull", &s.instant_pull_enabled)) {
            changed = true;
            g_state.SetToast(s.instant_pull_enabled ? "Auto-Pull ON" : "Auto-Pull OFF");
        }

        if (s.instant_pull_enabled) {
            ImGui::Indent(30);
            ImGui::Text("Pull Source Branch:");
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0.45f,0.45f,0.45f,1), "(current: %s)",
                m_cur_branch.empty() ? "N/A" : m_cur_branch.c_str());
            ImGui::SetNextItemWidth(300);
            std::string pullPreview = s.pull_branch.empty() ? "-- pick a branch --" : s.pull_branch;
            if (ImGui::BeginCombo("##pullbranch", pullPreview.c_str())) {
                if (m_branches.empty()) m_branches = GitQuery::AllBranches();
                for (auto& b : m_branches) {
                    bool isCurrent = (b == m_cur_branch);
                    bool sel = (s.pull_branch == b);
                    std::string label = isCurrent ? ("* " + b + "  [checked out]") : ("  " + b);
                    if (isCurrent)
                        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.9f, 1.0f, 1.0f));
                    if (ImGui::Selectable(label.c_str(), sel)) {
                        s.pull_branch = b;
                        changed = true;
                    }
                    if (isCurrent) ImGui::PopStyleColor();
                    if (sel) ImGui::SetItemDefaultFocus();
                }
                ImGui::Separator();
                if (ImGui::Selectable("  [Refresh list]")) {
                    m_branches   = GitQuery::AllBranches();
                    m_cur_branch = GitQuery::CurrentBranch();
                }
                ImGui::EndCombo();
            }
            if (s.pull_branch.empty())
                ImGui::TextColored(ImVec4(1,0.4f,0.4f,1), "  No branch selected.");
            ImGui::Unindent(30);
        }

        ImGui::Dummy(ImVec2(0, 20));

        // =====================================================================
        // SECTION 2 – LOCAL COPY GENERATION
        // =====================================================================
        RenderHeader("Local Copy Generation (LCG)");

        bool lcg = s.lcg_enabled || s.lcg_with_push;
        if (ImGui::Checkbox("Enable Local Backups", &lcg)) {
            if (!lcg) { s.lcg_enabled = false; s.lcg_with_push = false; }
            else        { s.lcg_enabled = true; }
            changed = true;
        }

        if (lcg) {
            ImGui::Indent(30);
            if (ImGui::RadioButton("Sync with Push", s.lcg_with_push))
                { s.lcg_with_push = true; s.lcg_enabled = false; changed = true; }
            ImGui::SameLine();
            if (ImGui::RadioButton("Time Based", s.lcg_enabled))
                { s.lcg_enabled = true; s.lcg_with_push = false; changed = true; }

            if (s.lcg_enabled) {
                ImGui::SetNextItemWidth(120);
                if (ImGui::InputInt("##lcgdelay", &s.lcg_delay)) {
                    if (s.lcg_delay < 1) s.lcg_delay = 1;
                    changed = true;
                }
                ImGui::SameLine(); ImGui::TextDisabled("minutes between backups");
            }

            ImGui::Dummy(ImVec2(0, 5));
            // Show selected path live
            ImGui::TextDisabled("Path: ");
            ImGui::SameLine();
            if (s.lcg_path.empty() || s.lcg_path == "NO PWD DEFINED") {
                ImGui::TextColored(ImVec4(1,0.4f,0.4f,1), "Not set");
            } else {
                ImGui::TextWrapped("%s", s.lcg_path.c_str());
            }

            if (ImGui::Button("Select Backup Directory...", ImVec2(260, 38))) {
                std::string path = FileUtil::PickFolder("Select LCG Backup Directory");
                if (!path.empty()) { s.lcg_path = path; changed = true; g_state.SetToast("Backup path updated."); }
            }
            ImGui::TextDisabled("Backups are stored in timestamped sub-folders.");
            ImGui::Unindent(30);
        }

        ImGui::Dummy(ImVec2(0, 20));

        // =====================================================================
        // SECTION 3 – COMMIT MESSAGE
        // =====================================================================
        RenderHeader("Default Commit Message");
        char cmsg[512];
        strcpy_s(cmsg, s.commit_message.c_str());
        ImGui::SetNextItemWidth(620);
        if (ImGui::InputTextMultiline("##cmsg", cmsg, 512, ImVec2(-1, 80))) {
            s.commit_message = cmsg;
            changed = true;
        }
        ImGui::TextDisabled("This message is used when Git-Buddy auto-commits your changes.");

        // =====================================================================
        // SECTION 4 – DIAGNOSTICS
        // =====================================================================
        ImGui::Dummy(ImVec2(0, 20));
        RenderHeader("Diagnostics & Health");
        ImGui::Text("Run a system-wide check to verify core logic and services.");
        if (ImGui::Button("Run System Health Check", ImVec2(260, 45))) {
            std::thread([]() {
                SystemHealthCheck::RunAllTests();
                g_state.SetToast("Health check complete. See terminal for details.");
            }).detach();
        }

        // =====================================================================
        // Save whenever anything changed
        // =====================================================================
        if (changed) {
            Settings::Update_Settings_File(s);
        }

        ImGui::EndGroup();
    }

private:
    std::vector<std::string> m_branches;
    std::string              m_cur_branch;
    int                      m_frame_counter = 0;

    void RenderHeader(const char* label) {
        ImGui::SetWindowFontScale(1.35f);
        ImGui::TextColored(ImVec4(0, 0.75f, 0.88f, 1), "%s", label);
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 8));
    }
};
