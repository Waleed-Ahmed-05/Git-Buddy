#pragma once
#include "../Core/AppState.h"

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
                // Branch creation logic
                g_state.show_new_branch_dialog = false;
                g_state.SetToast("Creating new branch...");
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
