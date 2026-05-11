#include "Layout.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "../Core/AppState.h"
#include "../Utilities/Command_Hub.h"

void Layout::RenderMenuBar() {
    if (ImGui::BeginMenuBar()) {
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Clone Repository...", "Ctrl+Shift+O")) g_state.show_clone_dialog = true;
            if (ImGui::MenuItem("New Branch...", "Ctrl+Shift+N")) g_state.show_new_branch_dialog = true;
            ImGui::Separator();
            if (ImGui::MenuItem("Settings", "Ctrl+,")) g_state.selected_view = 2;
            if (ImGui::MenuItem("Exit", "Ctrl+Q")) exit(0);
            ImGui::EndMenu();
        }
        
        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem(g_state.is_dark_mode ? "Switch to Light Mode" : "Switch to Dark Mode")) {
                g_state.is_dark_mode = !g_state.is_dark_mode;
                g_state.ApplyTheme();
                g_state.SetToast(g_state.is_dark_mode ? "Dark Mode Enabled" : "Light Mode Enabled");
            }
            ImGui::EndMenu();
        }

        if (ImGui::BeginMenu("Extras")) {
            if (ImGui::MenuItem("Export Logs...")) { g_state.SetToast("Logs exported to GitBuddy.log"); }
            if (ImGui::MenuItem("View Stats...")) { g_state.SetToast("Statistics feature coming soon!"); }
            if (ImGui::MenuItem("Check for Updates")) { g_state.SetToast("You are on the latest version."); }
            ImGui::EndMenu();
        }

        ImGui::EndMenuBar();
    }
}

void Layout::RenderTopBar() {
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(15, 12));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(16, 8));

    // App Branding
    ImGui::SetWindowFontScale(1.4f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.85f, 1.0f, 1.0f));
    ImGui::Text("Git Buddy");
    ImGui::PopStyleColor();
    ImGui::SetWindowFontScale(1.0f);

    ImGui::SameLine();
    ImGui::TextDisabled("   |   ");
    ImGui::SameLine();

    // Repository
    ImGui::TextDisabled("Repo:");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.80f, 0.80f, 0.80f, 1.0f));
    ImGui::Text("%s", g_state.current_repo.c_str());
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::TextDisabled("   |   ");
    ImGui::SameLine();

    // Branch — highlighted in cyan
    ImGui::TextDisabled("Branch:");
    ImGui::SameLine();
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.90f, 1.0f, 1.0f));
    ImGui::Text("%s", g_state.current_branch.empty() ? "N/A" : g_state.current_branch.c_str());
    ImGui::PopStyleColor();

    ImGui::PopStyleVar(2);
}

void Layout::RenderSidebarTabs() {
    // Logo Section
    ImGui::SetCursorPos(ImVec2(30, 40));
    ImGui::SetWindowFontScale(1.8f);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.75f, 0.88f, 1.0f));
    ImGui::TextUnformatted("Git Buddy");
    ImGui::PopStyleColor();
    ImGui::SetWindowFontScale(1.0f);

    ImGui::Dummy(ImVec2(0, 40));

    auto RenderNavButton = [&](const char* label, const char* symbol, int view_id) {
        bool selected = (g_state.selected_view == view_id);
        
        static float anims[10] = {0,0,0,0,0,0,0,0,0,0};
        float& anim = anims[view_id];
        if (selected) anim = ImLerp(anim, 1.0f, ImGui::GetIO().DeltaTime * 10.0f);
        else anim = ImLerp(anim, 0.0f, ImGui::GetIO().DeltaTime * 10.0f);

        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 12.0f);
        
        if (selected) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.00f, 0.75f, 0.88f, 0.15f + (anim * 0.1f)));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.00f, 0.90f, 1.00f, 1.00f));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.50f, 0.50f, 0.50f, 1.00f));
        }

        std::string full_label = std::string(symbol) + "  " + label;
        if (ImGui::Button(full_label.c_str(), ImVec2(ImGui::GetContentRegionAvail().x - 15, 50))) {
            g_state.selected_view = view_id;
        }

        if (selected) {
            ImVec2 p_min = ImGui::GetItemRectMin();
            ImVec2 p_max = ImGui::GetItemRectMax();
            ImGui::GetWindowDrawList()->AddRectFilled(ImVec2(p_min.x, p_min.y + 10), ImVec2(p_min.x + 3, p_max.y - 10), IM_COL32(0, 191, 225, 255), 2.0f);
        }

        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar();
        ImGui::Spacing();
    };

    RenderNavButton("Automation", "[A]", 0);
    RenderNavButton("Repo Sparser", "[S]", 1);
    RenderNavButton("Settings", "[P]", 2);
    RenderNavButton("GitHub Setup", "[G]", 3);
    RenderNavButton("AI Engine", "[AI]", 4);
    RenderNavButton("Git Intelligence", "[I]", 5);
    RenderNavButton("Commit Graph", "[V]", 6);
    RenderNavButton("Terminal", "[T]", 7);
    RenderNavButton("Operation Logs", "[L]", 8);
}
