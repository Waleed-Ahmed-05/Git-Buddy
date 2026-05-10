#pragma once
#include "BaseView.h"
#include "../Utilities/Installation_And_Configuration.h"
#include "../Utilities/GitQuery.h"
#include <thread>

class GithubConfigView : public BaseView {
public:
    void Render() override {
        // Refresh live git config on first render and every ~3 seconds
        m_frame_counter++;
        if (m_frame_counter == 1) LoadFromGit();
        if (m_frame_counter % 180 == 1 && !m_config_loaded) LoadFromGit();

        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "GitHub Workspace Setup");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);
        ImGui::BeginGroup();

        ImGui::TextWrapped("Configure your local workspace to link with a GitHub repository. "
                           "Git-Buddy reads your current git config automatically and fills in what it can.");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 20));

        // ---- Status badge: is git initialised? ----------------------------
        bool is_repo = GitQuery::IsGitRepo();
        if (is_repo) {
            ImGui::TextColored(ImVec4(0,1,0.4f,1), "[OK] Git repository detected");
        } else {
            ImGui::TextColored(ImVec4(1,0.4f,0.4f,1), "[!] No git repository in current directory");
        }
        ImGui::Dummy(ImVec2(0, 14));

        // ---- 2-column grid ------------------------------------------------
        ImGui::Columns(2, "gc_grid", false);
        ImGui::SetColumnWidth(0, 460);

        RenderField("GitHub Username",     "##gc_user",  "e.g. JohnDoe",           g_state.gc_username);
        RenderField("GitHub Email",        "##gc_email", "e.g. john@example.com",   g_state.gc_email);

        ImGui::NextColumn();

        RenderField("Repository Name",     "##gc_repo",  "e.g. MyProject",          g_state.gc_repo);
        RenderField("Personal Access Token","##gc_token","NONE or paste PAT here",  g_state.gc_token,
                    ImGuiInputTextFlags_Password);

        ImGui::Columns(1);

        // ---- Live Remote URL preview --------------------------------------
        ImGui::Dummy(ImVec2(0, 10));
        std::string remote = GitQuery::RemoteOriginUrl();
        if (!remote.empty()) {
            ImGui::TextDisabled("Current remote:");
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(0,0.85f,1,1), "%s", remote.c_str());
        }

        ImGui::Dummy(ImVec2(0, 20));

        // ---- Action buttons -----------------------------------------------
        if (ImGui::Button("Initialize & Link Repository", ImVec2(280, 48))) {
            RunValidateAndLink();
        }
        ImGui::SameLine();
        if (ImGui::Button("Reload from Git Config", ImVec2(200, 48))) {
            LoadFromGit();
            g_state.SetToast("Reloaded live git config.");
        }

        // ---- Async result message -----------------------------------------
        if (!m_result.empty()) {
            ImGui::Dummy(ImVec2(0, 10));
            bool err = m_result.rfind("[ERROR]", 0) == 0;
            ImGui::TextColored(err ? ImVec4(1,0.4f,0.4f,1) : ImVec4(0,1,0.4f,1),
                               "%s", m_result.c_str());
        }

        ImGui::EndGroup();
    }

private:
    std::string m_result;
    bool        m_config_loaded  = false;
    int         m_frame_counter  = 0;

    void LoadFromGit() {
        // Pre-fill from live git config
        std::string uname = GitQuery::ConfigUsername();
        std::string email = GitQuery::ConfigEmail();

        if (!uname.empty())  strcpy_s(g_state.gc_username, uname.c_str());
        if (!email.empty())  strcpy_s(g_state.gc_email,    email.c_str());

        // Try to extract repo name from remote URL
        std::string repo = GitQuery::RepoNameFromRemote();
        if (!repo.empty() && repo != "(no repo)")
            strcpy_s(g_state.gc_repo, repo.c_str());

        m_config_loaded = true;
    }

    void RenderField(const char* label, const char* id, const char* hint,
                     char* buf, ImGuiInputTextFlags flags = 0) {
        ImGui::Text("%s", label);
        ImGui::SetNextItemWidth(420);
        ImGui::InputTextWithHint(id, hint, buf, 128, flags);
        ImGui::Dummy(ImVec2(0, 10));
    }

    bool ValidateInputs() {
        if (strlen(g_state.gc_username) == 0) { SetErr("Username is required."); return false; }
        if (strlen(g_state.gc_email)    == 0) { SetErr("Email is required.");    return false; }
        if (strlen(g_state.gc_repo)     == 0) { SetErr("Repository name is required."); return false; }
        return true;
    }

    void SetErr(const char* msg) {
        m_result = std::string("[ERROR] ") + msg;
        g_state.SetToast(m_result);
        g_state.show_error_popup = true;
        g_state.error_popup_message = msg;
    }

    void RunValidateAndLink() {
        if (!ValidateInputs()) return;
        m_result = "";
        std::string user  = g_state.gc_username;
        std::string email = g_state.gc_email;
        std::string repo  = g_state.gc_repo;
        std::string token = strlen(g_state.gc_token) > 0 ? g_state.gc_token : "NONE";

        g_state.SetToast("Linking repository — please wait...");

        std::thread([user, email, repo, token, this]() {
            std::vector<std::string> creds = { user, email, repo, token };
            Configuration::Configure_Github(creds);

            // Update live state after configuration
            std::string newBranch = GitQuery::CurrentBranch();
            std::string newRepo   = GitQuery::RepoNameFromRemote();
            if (!newBranch.empty()) g_state.current_branch = newBranch;
            if (!newRepo.empty())   g_state.current_repo   = newRepo;

            m_result = "[OK] Repository linked successfully.";
            g_state.SetToast(m_result);
        }).detach();
    }
};
