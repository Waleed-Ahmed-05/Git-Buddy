// github_desktop_clone.cpp - Refactored Modular Version
// Compile with: cl /EHsc /std:c++17 /I . /I imgui GuiMain.cpp Views/*.cpp imgui/*.cpp imgui/backends/imgui_impl_win32.cpp imgui/backends/imgui_impl_dx11.cpp /link d3d11.lib dxgi.lib user32.lib /SUBSYSTEM:WINDOWS

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <shobjidl.h> 
#include <tchar.h>

#include "Core/AppState.h"
#include "Views/Layout.h"
#include "Views/SettingsView.h"
#include "Views/AutomationView.h"
#include "Views/RepoParserView.h"
#include "Views/AIView.h"
#include "Views/IntelligenceView.h"
#include "Views/CommitGraphView.h"
#include "Views/TerminalView.h"
#include "Views/GithubConfigView.h"
#include "Views/LogView.h"
#include "Views/Dialogs.h"

#include "Utilities/Settings.h"
#include "Utilities/Installation_And_Configuration.h"
#include "Utilities/GitQuery.h"
#include "Assets/UbuntuFont.h"
#include "Core/DatabaseService.h"

// Forward declarations
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();

// Notification System
void RenderToast() {
    if (g_state.toast_timer > 0.0f) {
        g_state.toast_timer -= ImGui::GetIO().DeltaTime;
        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x / 2.0f, ImGui::GetIO().DisplaySize.y - 100.0f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));
        ImGui::Begin("##Toast", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoNav | ImGuiWindowFlags_NoInputs | ImGuiWindowFlags_NoFocusOnAppearing);
        ImGui::TextColored(ImVec4(0, 1, 0.4f, 1), "%s", g_state.toast_message.c_str());
        ImGui::End();
    }
}

void RenderMainUI() {
    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking | ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;

    ImGui::Begin("MainDockspaceWindow", nullptr, window_flags);
    Layout::RenderMenuBar();

    ImGuiID dockspace_id = ImGui::GetID("MainDockSpace");
    ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_NoTabBar | ImGuiDockNodeFlags_PassthruCentralNode);

    static bool first_frame = true;
    if (first_frame) {
        first_frame = false;
        ImGui::DockBuilderRemoveNode(dockspace_id);
        ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_NoTabBar | ImGuiDockNodeFlags_DockSpace);
        ImGui::DockBuilderSetNodeSize(dockspace_id, viewport->WorkSize);

        // TopBar: 8% of height (enough for repo+branch display)
        ImGuiID dock_top  = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Up, 0.08f, nullptr, &dockspace_id);
        // Sidebar: 30% of remaining width
        ImGuiID dock_left = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Left, 0.30f, nullptr, &dockspace_id);
        // Content: remaining 70%
        
        ImGui::DockBuilderDockWindow("TopBar",  dock_top);
        ImGui::DockBuilderDockWindow("Sidebar", dock_left);
        ImGui::DockBuilderDockWindow("Content", dockspace_id);
        ImGui::DockBuilderFinish(dockspace_id);
    }
    ImGui::End();

    ImGui::Begin("TopBar", nullptr, ImGuiWindowFlags_NoTitleBar);
    Layout::RenderTopBar();
    ImGui::End();

    ImGui::Begin("Sidebar", nullptr, ImGuiWindowFlags_NoTitleBar);
    Layout::RenderSidebarTabs();
    ImGui::End();

    ImGui::Begin("Content", nullptr, ImGuiWindowFlags_NoTitleBar);
    switch (g_state.selected_view) {
        case 0: { static AutomationView v; v.Render(); break; }
        case 1: { static RepoParserView v; v.Render(); break; }
        case 2: { static SettingsView v; v.Render(); break; }
        case 3: { static GithubConfigView v; v.Render(); break; }
        case 4: { static AIView v; v.Render(); break; }
        case 5: { static IntelligenceView v; v.Render(); break; }
        case 6: { static CommitGraphView v; v.Render(); break; }
        case 7: { static TerminalView v; v.Render(); break; }
        case 8: { static LogView v; v.Render(); break; }
    }
    ImGui::End();

    Dialogs::RenderAll();

    // Error popup modal
    if (g_state.show_error_popup) {
        ImGui::OpenPopup("Validation Error##errpopup");
    }
    if (ImGui::BeginPopupModal("Validation Error##errpopup", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1.0f, 0.4f, 0.4f, 1.0f));
        ImGui::Text("  [!]  Action could not be completed");
        ImGui::PopStyleColor();
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 8));
        ImGui::TextWrapped("%s", g_state.error_popup_message.c_str());
        ImGui::Dummy(ImVec2(0, 12));
        if (ImGui::Button("   OK   ", ImVec2(120, 35))) {
            g_state.show_error_popup = false;
            g_state.error_popup_message = "";
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    RenderToast();
}

// Data
static ID3D11Device*            g_pd3dDevice = nullptr;
static ID3D11DeviceContext*     g_pd3dDeviceContext = nullptr;
static IDXGISwapChain*          g_pSwapChain = nullptr;
static ID3D11RenderTargetView*  g_mainRenderTargetView = nullptr;

// Main code
int main(int, char**)
{
    // Initialize COM for file dialogs
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    DatabaseService::Initialize();

    WNDCLASSEX wc = { sizeof(WNDCLASSEX), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, _T("GitBuddy"), nullptr };
    ::RegisterClassEx(&wc);
    HWND hwnd = ::CreateWindow(wc.lpszClassName, _T("Git-Buddy"), WS_OVERLAPPEDWINDOW, 100, 100, 1280, 800, nullptr, nullptr, wc.hInstance, nullptr);

    if (!CreateDeviceD3D(hwnd)) {
        CleanupDeviceD3D();
        ::UnregisterClass(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO(); (void)io;
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;           
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;         

    ImGui::StyleColorsDark();

    // ── Embedded Ubuntu Font (standalone – no .ttf file needed) ───────────────
    {
        ImGuiIO& font_io = ImGui::GetIO();
        // Load from memory-embedded byte array; ImGui takes ownership via font_compressed_data_ttf
        // The void* cast is needed because ImGui takes a non-const ptr but does not modify the data.
        font_io.Fonts->AddFontFromMemoryTTF(
            (void*)UbuntuFont_data,     // pointer to embedded TTF bytes
            (int)UbuntuFont_size,       // byte count
            17.0f,                      // pixel size
            nullptr,                    // font config (default)
            nullptr                     // glyph ranges (default Latin)
        );
        // Do NOT call Build() here – the DX11 backend will upload the texture on first NewFrame()
    }
    // ─────────────────────────────────────────────────────────────────────────

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    // Initial Theme Apply
    g_state.ApplyTheme();

    // ---- Populate live git state at startup ------------------------------
    {
        std::string branch = GitQuery::CurrentBranch();
        std::string repo   = GitQuery::CurrentRepoName();
        if (!branch.empty()) g_state.current_branch = branch;
        if (!repo.empty())   g_state.current_repo   = repo;
    }

    Installation::Ensure_Git_Installation();
    Settings::Read_Settings_File(g_state.settings);

    while (true) {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT) goto end;
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        RenderMainUI();

        ImGui::Render();
        // Use the theme's WindowBg as the clear color so it matches on theme switch
        ImVec4 bg = ImGui::GetStyle().Colors[ImGuiCol_WindowBg];
        const float clear_color_with_alpha[4] = { bg.x, bg.y, bg.z, 1.0f };
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, clear_color_with_alpha);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
        }
        g_pSwapChain->Present(1, 0); 
    }

end:
    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClass(wc.lpszClassName, wc.hInstance);
    
    DatabaseService::Shutdown();
    CoUninitialize();

    return 0;
}

// Helper functions
bool CreateDeviceD3D(HWND hWnd)
{
    DXGI_SWAP_CHAIN_DESC sd;
    ZeroMemory(&sd, sizeof(sd));
    sd.BufferCount = 2;
    sd.BufferDesc.Width = 0;
    sd.BufferDesc.Height = 0;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferDesc.RefreshRate.Numerator = 60;
    sd.BufferDesc.RefreshRate.Denominator = 1;
    sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = hWnd;
    sd.SampleDesc.Count = 1;
    sd.SampleDesc.Quality = 0;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    UINT createDeviceFlags = 0;
    D3D_FEATURE_LEVEL featureLevel;
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0, };
    if (D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags, featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain, &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext) != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D()
{
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

void CreateRenderTarget()
{
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget()
{
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg)
    {
    case WM_SIZE:
        if (g_pd3dDevice != nullptr && wParam != SIZE_MINIMIZED)
        {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, (UINT)LOWORD(lParam), (UINT)HIWORD(lParam), DXGI_FORMAT_UNKNOWN, 0);
            CreateRenderTarget();
        }
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU) 
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProc(hWnd, msg, wParam, lParam);
}