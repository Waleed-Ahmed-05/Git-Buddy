#pragma once
#include "BaseView.h"
#include "../Repo_Sparser.h"
#include "../Utilities/FileUtil.h"
#include "../Utilities/GitQuery.h"
#include <thread>

class RepoParserView : public BaseView {
public:
    void Render() override {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "Repository Sparser");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 20));
        ImGui::SetCursorPosX(40);
        ImGui::BeginGroup();

        ImGui::TextWrapped(
            "Extract specific files or directories from any public GitHub repository "
            "using git sparse-checkout — no need to clone the entire project.");
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 16));

        // ------------------------------------------------------------------
        // INPUT GRID
        // ------------------------------------------------------------------
        ImGui::Columns(2, "sp_cols", false);
        ImGui::SetColumnWidth(0, 480);

        Field("Target Repository", "##rp_name",    "e.g. Git-Buddy",          g_state.rp_name);
        Field("Owner / Username",  "##rp_owner",   "e.g. Waleed-Ahmed-05",    g_state.rp_owner);
        Field("Branch",            "##rp_branch",  "e.g. main",               g_state.rp_branch);
        Field("Path to Extract",   "##rp_content", "e.g. src/utils.cpp  or  src/", g_state.rp_extract);

        ImGui::NextColumn();

        // -- Destination picker --
        ImGui::Text("Destination Directory:");
        ImGui::BeginChild("DestBox", ImVec2(0, 50), true);
        if (g_state.rp_checkout_dir.empty() || g_state.rp_checkout_dir == "Choose a checkout directory")
            ImGui::TextColored(ImVec4(0.5f,0.5f,0.5f,1), "(not selected)");
        else
            ImGui::TextWrapped("%s", g_state.rp_checkout_dir.c_str());
        ImGui::EndChild();

        if (ImGui::Button("Browse Destination...", ImVec2(-1, 38))) {
            std::string path = FileUtil::PickFolder("Select Sparse-Checkout Destination");
            if (!path.empty()) {
                g_state.rp_checkout_dir = path;
                g_state.SetToast("Destination set.");
            }
        }
        ImGui::TextDisabled("The extracted folder will be placed inside here.");

        ImGui::Columns(1);
        ImGui::Dummy(ImVec2(0, 20));

        // ------------------------------------------------------------------
        // VALIDATION PREVIEW
        // ------------------------------------------------------------------
        bool valid = true;
        if (strlen(g_state.rp_name)  == 0) { Warn("Repository name is required."); valid = false; }
        if (strlen(g_state.rp_owner) == 0) { Warn("Owner username is required.");  valid = false; }
        if (strlen(g_state.rp_branch)== 0) { Warn("Branch name is required.");     valid = false; }
        if (g_state.rp_checkout_dir.empty() ||
            g_state.rp_checkout_dir == "Choose a checkout directory")
                                           { Warn("Select a destination folder."); valid = false; }

        // ------------------------------------------------------------------
        // ACTION BUTTONS
        // ------------------------------------------------------------------
        if (!valid) ImGui::BeginDisabled();
        if (ImGui::Button("Execute Sparse Checkout", ImVec2(280, 48))) {
            TriggerSparse();
        }
        if (!valid) ImGui::EndDisabled();

        ImGui::SameLine();
        if (ImGui::Button("Reset Fields", ImVec2(140, 48))) {
            memset(g_state.rp_name,    0, sizeof(g_state.rp_name));
            memset(g_state.rp_owner,   0, sizeof(g_state.rp_owner));
            memset(g_state.rp_branch,  0, sizeof(g_state.rp_branch));
            memset(g_state.rp_extract, 0, sizeof(g_state.rp_extract));
            g_state.rp_checkout_dir = "";
        }

        // -- Async status --
        if (!m_status.empty()) {
            ImGui::Dummy(ImVec2(0, 8));
            bool err = m_status.rfind("[ERROR]", 0) == 0;
            ImGui::TextColored(err ? ImVec4(1,0.4f,0.4f,1) : ImVec4(0,1,0.4f,1),
                               "%s", m_status.c_str());
        }

        ImGui::EndGroup();
    }

private:
    std::string m_status;

    void Field(const char* label, const char* id, const char* hint, char* buf) {
        ImGui::Text("%s", label);
        ImGui::SetNextItemWidth(440);
        ImGui::InputTextWithHint(id, hint, buf, 256);
        ImGui::Dummy(ImVec2(0, 8));
    }

    void Warn(const char* msg) {
        ImGui::TextColored(ImVec4(1, 0.45f, 0.2f, 1), "  [!] %s", msg);
    }

    void TriggerSparse() {
        m_status = "Running sparse checkout...";
        g_state.SetToast("Sparse checkout started...");

        std::string name  = g_state.rp_name;
        std::string owner = g_state.rp_owner;
        std::string dir   = g_state.rp_checkout_dir;
        std::string ext   = g_state.rp_extract;
        std::string branch= g_state.rp_branch;

        std::thread([name, owner, dir, ext, branch, this]() {
            std::vector<std::string> creds = { name, owner, dir, ext, branch };
            Sparsing::Initialize_Data_Sparser(creds);
            m_status = "[OK] Sparse checkout complete. Check destination folder.";
            g_state.SetToast(m_status);
        }).detach();
    }
};
