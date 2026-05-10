#include "AppState.h"
#include "imgui.h"
#include "imgui_internal.h"

// Define the global state instance
AppState g_state;

void AppState::ApplyTheme() {
    ImGuiStyle& style = ImGui::GetStyle();
    
    // Modern Rounded Look
    style.WindowRounding = 12.0f;
    style.ChildRounding = 10.0f;
    style.FrameRounding = 8.0f;
    style.PopupRounding = 10.0f;
    style.ScrollbarRounding = 12.0f;
    style.GrabRounding = 8.0f;
    style.TabRounding = 8.0f;
    style.WindowPadding = ImVec2(15, 15);
    style.FramePadding = ImVec2(10, 8);
    style.ItemSpacing = ImVec2(12, 10);
    
    ImVec4* colors = style.Colors;
    
    if (is_dark_mode) {
        // Dark Mode: Black / Gray / Cyan
        colors[ImGuiCol_WindowBg]         = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
        colors[ImGuiCol_ChildBg]          = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
        colors[ImGuiCol_PopupBg]          = ImVec4(0.08f, 0.08f, 0.08f, 0.98f);
        colors[ImGuiCol_MenuBarBg]        = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
        colors[ImGuiCol_TitleBg]          = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
        colors[ImGuiCol_TitleBgActive]    = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
        colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.04f, 0.04f, 0.04f, 1.00f);
        colors[ImGuiCol_Header]           = ImVec4(0.00f, 0.75f, 0.88f, 0.20f);
        colors[ImGuiCol_HeaderHovered]    = ImVec4(0.00f, 0.75f, 0.88f, 0.40f);
        colors[ImGuiCol_HeaderActive]     = ImVec4(0.00f, 0.75f, 0.88f, 0.60f);
        colors[ImGuiCol_Button]           = ImVec4(0.12f, 0.12f, 0.12f, 1.00f);
        colors[ImGuiCol_ButtonHovered]    = ImVec4(0.00f, 0.75f, 0.88f, 0.50f);
        colors[ImGuiCol_ButtonActive]     = ImVec4(0.00f, 0.75f, 0.88f, 1.00f);
        colors[ImGuiCol_FrameBg]          = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
        colors[ImGuiCol_FrameBgHovered]   = ImVec4(0.15f, 0.15f, 0.15f, 1.00f);
        colors[ImGuiCol_FrameBgActive]    = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
        colors[ImGuiCol_Text]             = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
        colors[ImGuiCol_TextDisabled]     = ImVec4(0.50f, 0.50f, 0.50f, 1.00f);
        colors[ImGuiCol_CheckMark]        = ImVec4(0.00f, 0.90f, 1.00f, 1.00f);
        colors[ImGuiCol_SliderGrab]       = ImVec4(0.00f, 0.75f, 0.88f, 1.00f);
        colors[ImGuiCol_SliderGrabActive] = ImVec4(0.00f, 0.90f, 1.00f, 1.00f);
        colors[ImGuiCol_Border]           = ImVec4(0.20f, 0.20f, 0.20f, 0.50f);
        colors[ImGuiCol_Separator]        = ImVec4(0.20f, 0.20f, 0.20f, 1.00f);
        colors[ImGuiCol_Tab]              = ImVec4(0.08f, 0.08f, 0.08f, 1.00f);
        colors[ImGuiCol_TabHovered]       = ImVec4(0.00f, 0.75f, 0.88f, 0.40f);
        colors[ImGuiCol_TabActive]        = ImVec4(0.00f, 0.60f, 0.75f, 1.00f);
        colors[ImGuiCol_ScrollbarBg]      = ImVec4(0.06f, 0.06f, 0.06f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab]    = ImVec4(0.25f, 0.25f, 0.25f, 1.00f);
    } else {
        // Light Mode: White / LightGray / Cyan
        colors[ImGuiCol_WindowBg]         = ImVec4(0.96f, 0.96f, 0.96f, 1.00f);
        colors[ImGuiCol_ChildBg]          = ImVec4(0.98f, 0.98f, 0.98f, 1.00f);
        colors[ImGuiCol_PopupBg]          = ImVec4(1.00f, 1.00f, 1.00f, 0.98f);
        colors[ImGuiCol_MenuBarBg]        = ImVec4(0.88f, 0.88f, 0.88f, 1.00f);
        colors[ImGuiCol_TitleBg]          = ImVec4(0.88f, 0.88f, 0.88f, 1.00f);
        colors[ImGuiCol_TitleBgActive]    = ImVec4(0.88f, 0.88f, 0.88f, 1.00f);
        colors[ImGuiCol_TitleBgCollapsed] = ImVec4(0.88f, 0.88f, 0.88f, 1.00f);
        colors[ImGuiCol_Header]           = ImVec4(0.00f, 0.75f, 0.88f, 0.15f);
        colors[ImGuiCol_HeaderHovered]    = ImVec4(0.00f, 0.75f, 0.88f, 0.30f);
        colors[ImGuiCol_HeaderActive]     = ImVec4(0.00f, 0.75f, 0.88f, 0.50f);
        colors[ImGuiCol_Button]           = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
        colors[ImGuiCol_ButtonHovered]    = ImVec4(0.00f, 0.75f, 0.88f, 0.40f);
        colors[ImGuiCol_ButtonActive]     = ImVec4(0.00f, 0.75f, 0.88f, 0.80f);
        colors[ImGuiCol_FrameBg]          = ImVec4(1.00f, 1.00f, 1.00f, 1.00f);
        colors[ImGuiCol_FrameBgHovered]   = ImVec4(0.95f, 0.95f, 0.95f, 1.00f);
        colors[ImGuiCol_FrameBgActive]    = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
        colors[ImGuiCol_Text]             = ImVec4(0.10f, 0.10f, 0.10f, 1.00f);
        colors[ImGuiCol_TextDisabled]     = ImVec4(0.55f, 0.55f, 0.55f, 1.00f);
        colors[ImGuiCol_CheckMark]        = ImVec4(0.00f, 0.60f, 0.80f, 1.00f);
        colors[ImGuiCol_SliderGrab]       = ImVec4(0.00f, 0.75f, 0.88f, 0.80f);
        colors[ImGuiCol_SliderGrabActive] = ImVec4(0.00f, 0.90f, 1.00f, 1.00f);
        colors[ImGuiCol_Border]           = ImVec4(0.80f, 0.80f, 0.80f, 0.50f);
        colors[ImGuiCol_Separator]        = ImVec4(0.85f, 0.85f, 0.85f, 1.00f);
        colors[ImGuiCol_Tab]              = ImVec4(0.90f, 0.90f, 0.90f, 1.00f);
        colors[ImGuiCol_TabHovered]       = ImVec4(0.00f, 0.75f, 0.88f, 0.30f);
        colors[ImGuiCol_TabActive]        = ImVec4(0.00f, 0.60f, 0.75f, 0.60f);
        colors[ImGuiCol_ScrollbarBg]      = ImVec4(0.96f, 0.96f, 0.96f, 1.00f);
        colors[ImGuiCol_ScrollbarGrab]    = ImVec4(0.75f, 0.75f, 0.75f, 1.00f);
    }
}
