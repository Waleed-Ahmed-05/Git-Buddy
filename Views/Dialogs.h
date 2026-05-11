#pragma once
#include "../Core/AppState.h"
#include "../Utilities/GitQuery.h"

class Dialogs {
public:
    static void RenderAll() {
        if (g_state.show_clone_dialog) RenderCloneDialog();
        if (g_state.show_new_branch_dialog) RenderNewBranchDialog();
        if (g_state.show_manage_remotes) RenderManageRemotes();
    }

private:
    static void RenderCloneDialog() {
        if (ImGui::Begin("Clone Repository", &g_state.show_clone_dialog)) {
            ImGui::InputText("Repository URL", g_state.clone_url, 512);
            if (ImGui::Button("Clone")) {
                // Clone logic
                g_state.show_clone_dialog = false;
                g_state.SetToast("Cloning repository...");
            }
            ImGui::End();
        }
    }

    static void RenderNewBranchDialog() {
        if (ImGui::Begin("New Branch", &g_state.show_new_branch_dialog)) {
            ImGui::InputText("Branch Name", g_state.new_branch_name, 128);
            if (ImGui::Button("Create")) {
                auto res = GitQuery::CreateBranch(g_state.new_branch_name);
                if (res.first) {
                    g_state.SetToast("Created branch: " + std::string(g_state.new_branch_name));
                    g_state.force_branch_refresh = true;
                } else {
                    g_state.SetToast("Failed to create branch");
                    g_state.show_error_popup = true;
                    g_state.error_popup_message = res.second;
                }
                g_state.show_new_branch_dialog = false;
                memset(g_state.new_branch_name, 0, 128);
            }
            ImGui::End();
        }
    }

    static void RenderManageRemotes() {
        if (ImGui::Begin("Manage Remotes", &g_state.show_manage_remotes)) {
            // Remotes management logic
            ImGui::End();
        }
    }
};
