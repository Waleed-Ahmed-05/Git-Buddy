// github_desktop_clone.cpp - Exact GitHub Desktop UI Clone (FIXED)
// Compile with: cl /EHsc /std:c++17 /I imgui github_desktop_clone.cpp imgui/*.cpp imgui/backends/imgui_impl_win32.cpp imgui/backends/imgui_impl_dx11.cpp /link d3d11.lib dxgi.lib user32.lib /SUBSYSTEM:WINDOWS

#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <shobjidl.h> // For file explorer
#include <tchar.h>
#include <vector>
#include <string>
#include <cstring>
#include <mutex>
#include <sstream>
#include <thread>
#include <atomic>
#include <iostream>
#include <io.h>
#include <fcntl.h>
#include <mutex>


#include "Utilities/Libraries.h"
#include "Utilities/Command_Hub.h"
#include "Utilities/Menus_And_Add_ons.h"
#include "Utilities/Installation_And_Configuration.h"
#include "Utilities/Settings.h"

#include "Git_Auto_Sync.h"
#include "Local_Copy_Generation.h"
#include "Repo_Sparser.h"

// AI Integration Includes
#include "AI_Services/AIIntegrationService.h"
#include "AI_Services/AISettings.h"


// ============================================================================
// Application State
// ============================================================================

struct AppState {
    // Selected view: 0 = start, 1 = repo parser, 2 = settings, 3 = configure github, 4 = AI features
    int selected_view = 2; 

    // Git Buddy Settings (Backend Data)
    std::vector<std::string> settings = std::vector<std::string>(10);
    std::vector<std::string> github_credentials = std::vector<std::string>(5);

    std::atomic<bool> termination_status{true};
    bool automation_running = false;

    // Log Redirection
    std::mutex log_mutex;
    std::string console_logs;
    
    // UI Buffers for inputs
    char commit_message_buf[512] = "";
    
    // Repo Parser Inputs
    char rp_name[256] = "";
    char rp_owner[256] = "";
    char rp_extract[256] = "";
    char rp_branch[256] = "";
    std::string rp_checkout_dir = "Choose a checkout directory";

    // Github Config Inputs
    char gc_username[128] = "";
    char gc_email[128] = "";
    char gc_repo[128] = "";
    char gc_token[128] = "";

    // UI States
    std::string current_repo = "git-buddy";
    std::string current_branch = "main";
    std::string pr_number = "";
    std::string last_fetched = "Never";
    
    char user_name[128] = "";
    char user_email[128] = "";
    char commit_summary[256] = "";
    char commit_description[512] = "";

    bool show_clone_dialog = false;
    bool show_new_branch_dialog = false;
    bool show_settings_dialog = false;
    bool show_manage_remotes = false;
    char clone_url[512] = "";
    char new_branch_name[128] = "";
    char remote_name[128] = "";
    char remote_url[512] = "";
    
    // Animation states
    float anim_timer = 1.0f;
    int prev_view = 2;
    float sidebar_anim = 0.0f;
    
    // ===== AI FEATURES =====
    char ai_api_key[512] = "";
    bool ai_initialized = false;
    std::string ai_status_message = "";
    std::string ai_status_prev = "";   // for detecting message change in UI loop
    bool ai_status_is_error = false;   // true = don't auto-clear
    bool ai_operation_running = false;
    std::mutex ai_mutex; // Protects ai_status_message, generated_doc_preview, ai_operation_running
    
    // Documentation generation
    int doc_generation_type = 0; // 0=Full, 1=Commit, 2=Staged
    char target_file[256] = "";   // source code file to analyze
    char doc_save_path[512] = ""; // where to save the output .md file
    char commit_hash[256] = "";
    std::string generated_doc_preview = "";
    bool force_branch_refresh = false;
};

AppState g_state;

// ============================================================================
// Forward declarations
// ============================================================================
LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
bool CreateDeviceD3D(HWND hWnd);
void CleanupDeviceD3D();
void CreateRenderTarget();
void CleanupRenderTarget();

// ============================================================================
// Menu Bar Rendering
// ============================================================================

void RenderMenuBar() {
    if (ImGui::BeginMenuBar()) {
        // File Menu
        if (ImGui::BeginMenu("File")) {
            if (ImGui::MenuItem("Clone Repository...", "Ctrl+Shift+O")) {
                g_state.show_clone_dialog = true;
            }
            ImGui::Separator();
            if (ImGui::MenuItem("New Branch...", "Ctrl+Shift+N")) {
                g_state.show_new_branch_dialog = true;
            }
            if (ImGui::MenuItem("View Branch History", "Ctrl+H")) {
                // View branch history
            }
            if (ImGui::MenuItem("Manage Branches...")) {
                // Manage branches
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Open in File Explorer", "Ctrl+Shift+F")) {
                // Open in explorer
            }
            if (ImGui::MenuItem("Open in Command Prompt", "Ctrl+Shift+C")) {
                // Open in terminal
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Manage Remotes...")) {
                g_state.show_manage_remotes = true;
            }
            if (ImGui::MenuItem("Settings", "Ctrl+,")) {
                g_state.show_settings_dialog = true;
            }
            ImGui::Separator();
            if (ImGui::MenuItem("Exit", "Ctrl+Q")) {
                exit(0);
            }
            ImGui::EndMenu();
        }

        // Edit Menu
        if (ImGui::BeginMenu("Edit")) {
            if (ImGui::MenuItem("Undo", "Ctrl+Z")) {}
            if (ImGui::MenuItem("Redo", "Ctrl+Y")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Cut", "Ctrl+X")) {}
            if (ImGui::MenuItem("Copy", "Ctrl+C")) {}
            if (ImGui::MenuItem("Paste", "Ctrl+V")) {}
            ImGui::EndMenu();
        }

        // View Menu
        if (ImGui::BeginMenu("View")) {
            if (ImGui::MenuItem("Changes", "Ctrl+1")) {}
            if (ImGui::MenuItem("History", "Ctrl+2")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Pull Requests", "Ctrl+3")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Increase Font Size", "Ctrl+=")) {}
            if (ImGui::MenuItem("Decrease Font Size", "Ctrl+-")) {}

            ImGui::EndMenu();
        }

        // Repository Menu
        if (ImGui::BeginMenu("Repository")) {
            if (ImGui::MenuItem("Commit or Stash...", "Ctrl+Shift+C")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Fetch", "Ctrl+Shift+F")) {}
            if (ImGui::MenuItem("Pull", "Ctrl+Shift+P")) {}
            if (ImGui::MenuItem("Push", "Ctrl+Shift+U")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Sync (Pull then Push)", "Ctrl+Shift+S")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("View on GitHub", "Ctrl+G")) {}
            ImGui::EndMenu();
        }

        // Branch Menu
        if (ImGui::BeginMenu("Branch")) {
            if (ImGui::MenuItem("New Branch...", "Ctrl+Shift+N")) {}
            if (ImGui::MenuItem("Switch to Branch...")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Merge into Current Branch...")) {}
            if (ImGui::MenuItem("Rebase Current Branch...")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Stash Changes...")) {}
            if (ImGui::MenuItem("Pop Stash...")) {}
            ImGui::EndMenu();
        }

        // Help Menu
        if (ImGui::BeginMenu("Help")) {
            if (ImGui::MenuItem("About GitBuddy")) {}
            if (ImGui::MenuItem("Check for Updates")) {}
            ImGui::Separator();
            if (ImGui::MenuItem("Documentation")) {}
            if (ImGui::MenuItem("Report Issue")) {}
            ImGui::EndMenu();
        }

        ImGui::EndMenuBar();
    }
}

// ============================================================================
// Top Bar Rendering (GitHub Desktop style)
// ============================================================================

void RenderTopBar() {
    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(10, 8));
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(12, 4));

    // First row: Repository and branch info
    ImGui::BeginGroup();

    // Current repository (cyan glow)
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.9f, 1.0f, 1.0f));
    ImGui::TextUnformatted(g_state.current_repo.c_str());
    ImGui::PopStyleColor();

    ImGui::SameLine();
    ImGui::TextDisabled("|"); 
    ImGui::SameLine();

    // Current branch with neon icon
    std::string branchText = "\xE2\x8E\x87 " + g_state.current_branch;
    ImGui::TextUnformatted(branchText.c_str());

    ImGui::EndGroup();

    // Right side - Pull origin button and last fetched
    ImGui::SameLine(ImGui::GetContentRegionAvail().x - 180);

    ImGui::BeginGroup();

    // Pull origin button (Neon Cyan)
    if (ImGui::Button("Fetch Origin", ImVec2(110, 0))) {
        // Fetch action
    }

    ImGui::SameLine();
    ImGui::TextDisabled("v");

    ImGui::EndGroup();

    ImGui::PopStyleVar(2);
    
    // Bottom border
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    draw_list->AddLine(ImVec2(p.x - 100, p.y), ImVec2(p.x + ImGui::GetWindowWidth(), p.y), IM_COL32(0, 191, 225, 50), 1.0f);
    ImGui::Dummy(ImVec2(0, 5));
}

// ============================================================================
// Sidebar Tabs
// ============================================================================

void RenderSidebarTabs() {
    // Git Buddy Header with Neon Icon
    ImGui::SetCursorPos(ImVec2(25, 35));
    ImDrawList* draw_list = ImGui::GetWindowDrawList();
    ImVec2 p = ImGui::GetCursorScreenPos();
    draw_list->AddCircleFilled(ImVec2(p.x + 10, p.y + 15), 6.0f, IM_COL32(0, 191, 225, 255));
    draw_list->AddCircle(ImVec2(p.x + 10, p.y + 15), 10.0f, IM_COL32(0, 191, 225, (int)(g_state.sidebar_anim * 150)), 20, 2.0f);
    
    ImGui::SetCursorPosX(55);
    ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.0f, 0.75f, 0.88f, 1.0f));
    ImGui::SetWindowFontScale(1.6f);
    ImGui::TextUnformatted("Git Buddy");
    ImGui::SetWindowFontScale(1.0f);
    ImGui::PopStyleColor();

    ImGui::Dummy(ImVec2(0.0f, 50.0f)); 

    auto RenderNavButton = [&](const char* label, int view_id) {
        bool selected = (g_state.selected_view == view_id);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 10.0f);
        
        if (selected) {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.00f, 0.75f, 0.88f, 0.20f));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.00f, 0.90f, 1.00f, 1.00f));
        } else {
            ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0, 0, 0, 0));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0.50f, 0.60f, 0.70f, 1.00f));
        }

        ImVec2 cur_pos = ImGui::GetCursorPos();
        if (ImGui::Button(label, ImVec2(ImGui::GetContentRegionAvail().x - 10, 45))) {
            if (g_state.selected_view != view_id) {
                g_state.prev_view = g_state.selected_view;
                g_state.selected_view = view_id;
                g_state.anim_timer = 0.0f; // Start fade animation
            }
        }
        
        if (selected) {
            // Glowing Indicator bar
            ImVec2 p_min = ImGui::GetItemRectMin();
            ImVec2 p_max = ImGui::GetItemRectMax();
            draw_list->AddRectFilled(ImVec2(p_min.x - 2, p_min.y + 10), ImVec2(p_min.x + 2, p_max.y - 10), IM_COL32(0, 191, 225, 255), 2.0f);
        }

        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar();
        ImGui::Spacing();
    };

    if (!CMD::Is_Git_Initialized()) {
        RenderNavButton("Configure Github", 3);
    }
    RenderNavButton("Start Git Buddy", 0);
    RenderNavButton("Use Repo Parser", 1);
    RenderNavButton("Settings", 2);
    RenderNavButton("🤖 AI Features", 4);
}

// ============================================================================
// Helper functions
// ============================================================================

bool OpenDirectoryDialog(std::string& outPath) {
    bool success = false;
    IFileDialog* pfd = nullptr;
    if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd)))) {
        DWORD dwOptions;
        if (SUCCEEDED(pfd->GetOptions(&dwOptions))) {
            pfd->SetOptions(dwOptions | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);
        }
        if (SUCCEEDED(pfd->Show(nullptr))) {
            IShellItem* psi = nullptr;
            if (SUCCEEDED(pfd->GetResult(&psi))) {
                PWSTR pszPath = nullptr;
                if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &pszPath))) {
                    std::wstring ws(pszPath);
                    outPath = std::string(ws.begin(), ws.end());
                    CoTaskMemFree(pszPath);
                    success = true;
                }
                psi->Release();
            }
        }
        pfd->Release();
    }
    return success;
}

// ============================================================================
// Changes Sidebar (Left Panel)
// ============================================================================

void RenderChangesSidebar() {
    // Removed old github desktop changes sidebar list, handled by RenderSidebarTabs navigation now
}

// ============================================================================
// Diff Viewer (Main Panel)
// ============================================================================

void RenderDiffViewer() {
    // Fade-in animation for content
    float alpha = g_state.anim_timer;
    ImGui::PushStyleVar(ImGuiStyleVar_Alpha, alpha);

    if (g_state.selected_view == 2) {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(1.8f);
        ImGui::TextUnformatted("Settings");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0.0f, 40.0f));
        ImGui::SetCursorPosX(60);
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(20, 20));
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(5, 5));
        ImGui::SetWindowFontScale(1.4f);

        bool changed = false;
        
        // Auto Push
        bool auto_push = (g_state.settings[0] == "1");
        if (ImGui::Checkbox("Enable auto Push", &auto_push)) {
            g_state.settings[0] = auto_push ? "1" : "0";
            changed = true;
        }

        if (auto_push) {
            ImGui::Indent(30.0f);
            ImGui::SetWindowFontScale(1.0f);

            // Generate dropdown display text
            std::string combo_preview = g_state.settings[8].empty() || g_state.settings[8] == "0" ? "Select Branch" : g_state.settings[8];

            // Dropdown state handling using detached thread to prevent UI freezing
            static std::vector<std::string> local_branches;
            static std::atomic<bool> is_fetching_branches{false};
            static bool combo_is_open_last_frame = false;

            if (is_fetching_branches) {
                combo_preview = "Fetching branches...";
            }

            // Re-fetch branches if user strictly toggles dropdown down
            bool is_combo_open = ImGui::BeginCombo("Select Branch for Push", combo_preview.c_str());

            if (is_combo_open) {
                if ((!combo_is_open_last_frame || g_state.force_branch_refresh) && !is_fetching_branches) {
                    is_fetching_branches = true;
                    g_state.force_branch_refresh = false;
                    std::thread([]() {
                        Git::Get_Git_All_Branches();
                        std::vector<std::string> temp_branches;
                        std::ifstream branch_file("All_Branches.txt");
                        std::string b_line;
                        while(std::getline(branch_file, b_line)) {
                            if(!b_line.empty()) {
                                // Trim leading spaces and '*'
                                size_t first = b_line.find_first_not_of(" *");
                                if (first != std::string::npos) {
                                    b_line.erase(0, first);
                                }
                                
                                // Handle remote branches: "remotes/origin/branch-name"
                                if (b_line.find("remotes/origin/") == 0) {
                                    b_line.erase(0, 15); // remove "remotes/origin/"
                                }
                                
                                // Ignore HEAD
                                if (b_line.find("HEAD ->") != std::string::npos) continue;
                                
                                if (!b_line.empty()) {
                                    temp_branches.push_back(b_line);
                                }
                            }
                        }
                        branch_file.close();
                        CMD::Remove_File("All_Branches.txt");

                        // Unique and Sort
                        std::sort(temp_branches.begin(), temp_branches.end());
                        temp_branches.erase(std::unique(temp_branches.begin(), temp_branches.end()), temp_branches.end());

                        if(temp_branches.empty()) {
                            temp_branches.push_back("main");
                        }
                        local_branches = temp_branches;
                        is_fetching_branches = false;
                    }).detach();
                }

                if (is_fetching_branches) {
                    ImGui::Selectable("Fetching branches...", false, ImGuiSelectableFlags_Disabled);
                } else {
                    for (const auto& branch : local_branches) {
                        bool is_selected = (g_state.settings[8] == branch);
                        if (ImGui::Selectable(branch.c_str(), is_selected)) {
                            g_state.settings[8] = branch; // Update the push setting directly matching selection
                            changed = true;
                            
                            // Checkout the branch and update current state
                            std::string b_name = branch;
                            std::thread([b_name]() {
                                std::string cmd = "git checkout " + b_name;
                                CMD::Execute_CLI_Command(cmd);
                                
                                // Update current branch in UI
                                Git::Get_Git_Branch();
                                std::ifstream b_file("Branch.txt");
                                std::string current;
                                if (std::getline(b_file, current)) {
                                    g_state.current_branch = current;
                                }
                                b_file.close();
                                CMD::Remove_File("Branch.txt");
                            }).detach();
                        }
                        if (is_selected) ImGui::SetItemDefaultFocus();
                    }
                }
                ImGui::EndCombo();
            }

            combo_is_open_last_frame = is_combo_open;

            ImGui::SameLine();

            static char new_branch_buf[128] = "";
            ImGui::SetNextItemWidth(150.0f);
            ImGui::InputTextWithHint("##newbranch", "New branch name", new_branch_buf, sizeof(new_branch_buf));

            ImGui::SameLine();
            if (ImGui::Button("Create Branch")) {
                if (strlen(new_branch_buf) > 0) {
                    // Try checkout -b first (standard), if it fails create an empty commit to initialize the repo and try again
                    std::string cmd = "git checkout -b " + std::string(new_branch_buf) + " || (git commit --allow-empty -m \"Initial commit\" && git checkout -b " + std::string(new_branch_buf) + ")";
                    CMD::Execute_CLI_Command(cmd);
                    g_state.settings[8] = new_branch_buf; // Immediately select the newly created branch
                    new_branch_buf[0] = '\0';
                    changed = true;
                    g_state.force_branch_refresh = true;
                }
            }

            int delay = std::stoi(g_state.settings[1]);
            ImGui::SetNextItemWidth(100.0f);
            if (ImGui::InputInt(" delay duration (minutes)", &delay)) {
                if (delay < 1) delay = 1;
                g_state.settings[1] = std::to_string(delay);
                changed = true;
            }
            ImGui::SetWindowFontScale(1.4f);
            ImGui::Unindent(30.0f);
        }

        // Instant Pull
        bool instant_pull = (g_state.settings[2] == "1");
        if (ImGui::Checkbox("Enable auto Pull", &instant_pull)) {
            g_state.settings[2] = instant_pull ? "1" : "0";
            changed = true;
        }

        if (instant_pull) {
            ImGui::Indent(30.0f);
            ImGui::SetWindowFontScale(1.0f);

            static char pull_branch_buf[128] = "";
            if (pull_branch_buf[0] == '\0' && !g_state.settings[9].empty()) {
                strcpy_s(pull_branch_buf, g_state.settings[9].c_str());
            }

            ImGui::SetNextItemWidth(200.0f);
            ImGui::InputTextWithHint("##pullbranch", "Branch for pull", pull_branch_buf, sizeof(pull_branch_buf));

            ImGui::SameLine();
            if (ImGui::Button("Set Pull Branch") && strlen(pull_branch_buf) > 0) {
                if (Git::Check_Remote_Branch_Exists(pull_branch_buf)) {
                    g_state.settings[9] = pull_branch_buf;
                    changed = true;
                    std::cout << "[GUI] Successfully set pull branch to: " << pull_branch_buf << "\n";
                } else {
                    ImGui::OpenPopup("Branch Not Found");
                }
            }

            if (ImGui::BeginPopupModal("Branch Not Found", NULL, ImGuiWindowFlags_AlwaysAutoResize)) {
                ImGui::Text("The specified branch does not exist remotely!");
                ImGui::Separator();
                if (ImGui::Button("OK", ImVec2(120, 0))) {
                    ImGui::CloseCurrentPopup();
                }
                ImGui::EndPopup();
            }

            ImGui::SetWindowFontScale(1.4f);
            ImGui::Unindent(30.0f);
        }

        // Local Copy Generation
        bool lcg = (g_state.settings[5] == "1" || g_state.settings[4] == "1");
        if (ImGui::Checkbox("Local copy generation", &lcg)) {
            if (!lcg) {
                g_state.settings[4] = "0";
                g_state.settings[5] = "0";
            } else {
                g_state.settings[5] = "1"; // Default to duration based
            }
            changed = true;
        }

        if (lcg) {
            ImGui::Indent(30.0f);
            ImGui::SetWindowFontScale(1.0f);
            
            bool with_push = (g_state.settings[4] == "1");
            if (ImGui::RadioButton("Enable with Git Push", with_push)) {
                g_state.settings[4] = "1";
                g_state.settings[5] = "0";
                changed = true;
            }
            if (ImGui::RadioButton("Enable with Delay Duration", !with_push)) {
                g_state.settings[4] = "0";
                g_state.settings[5] = "1";
                changed = true;
            }

            if (!with_push) {
                int lcg_delay = std::stoi(g_state.settings[6]);
                ImGui::SetNextItemWidth(100.0f);
                if (ImGui::InputInt(" LCG delay duration (minutes)", &lcg_delay)) {
                    if (lcg_delay < 1) lcg_delay = 1;
                    g_state.settings[6] = std::to_string(lcg_delay);
                    changed = true;
                }
            }
            
            ImGui::SetWindowFontScale(1.4f);
            ImGui::Unindent(30.0f);
        }

        ImGui::Dummy(ImVec2(0.0f, 10.0f));

        if (ImGui::Button("Choose local copy generation directory")) {
            std::string chosen_path;
            if (OpenDirectoryDialog(chosen_path)) {
                g_state.settings[7] = chosen_path;
                changed = true;
            }
        }
        ImGui::Text("Current PWD: %s", g_state.settings[7].c_str());

        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::Text("Automated Commit Message:");
        ImGui::SameLine(340.0f);
        ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.00f, 0.60f, 0.75f, 0.25f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.00f, 0.75f, 0.88f, 0.50f));
        bool ai_busy = g_state.ai_operation_running;
        if (ai_busy) ImGui::BeginDisabled();
        if (ImGui::Button(ai_busy ? "Generating..." : "\xE2\x9C\xA8 Generate via AI", ImVec2(170, 0)))
        {
            if (!AIIntegrationService::IsInitialized()) {
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.ai_status_message = "\xE2\x9C\x97 Please configure API key in the AI Features tab first!";
            } else {
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_operation_running = true;
                    g_state.ai_status_message = "\xE2\x8C\x9B Generating commit message...";
                }
                std::cout << "[Settings] Triggering AI commit message generation...\n";
                std::thread([&]() {
                    std::string msg = AIIntegrationService::GenerateCommitMessage(g_state.current_branch);
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    if (msg.find("[ERROR]") == std::string::npos && msg.find("[INFO]") == std::string::npos) {
                        strncpy_s(g_state.commit_message_buf, sizeof(g_state.commit_message_buf),
                            msg.c_str(), sizeof(g_state.commit_message_buf) - 1);
                        g_state.settings[3] = g_state.commit_message_buf;
                        Settings::Update_Settings_File(g_state.settings);
                        g_state.ai_status_message = "\xE2\x9C\x93 Commit message generated!";
                    } else {
                        g_state.ai_status_message = msg;
                    }
                    g_state.ai_operation_running = false;
                }).detach();
            }
        }
        if (ai_busy) ImGui::EndDisabled();
        ImGui::PopStyleColor(2);

        if (ImGui::InputTextMultiline("##commitmsg", g_state.commit_message_buf, sizeof(g_state.commit_message_buf), ImVec2(800, 80))) {
            g_state.settings[3] = g_state.commit_message_buf;
            changed = true;
        }

        // Show AI status inline if it has a message
        if (!g_state.ai_status_message.empty()) {
            bool is_ok = (g_state.ai_status_message.find("\xE2\x9C\x93") != std::string::npos);
            bool is_pending = (g_state.ai_status_message.find("\xE2\x8C\x9B") != std::string::npos);
            ImVec4 col = is_ok ? ImVec4(0.0f,1.0f,0.4f,1.0f) : is_pending ? ImVec4(1.0f,0.85f,0.0f,1.0f) : ImVec4(1.0f,0.3f,0.3f,1.0f);
            ImGui::TextColored(col, "%s", g_state.ai_status_message.c_str());
        }

        if (changed) {
            Settings::Update_Settings_File(g_state.settings);
        }

        ImGui::SetWindowFontScale(1.0f);
        ImGui::PopStyleVar(2);
        ImGui::EndGroup();

    } else if (g_state.selected_view == 0) {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(1.8f);
        ImGui::TextUnformatted("Start Git Buddy");
        ImGui::SetWindowFontScale(1.0f);
        
        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::SetCursorPosX(40);
        
        if (g_state.automation_running) {
            if (ImGui::Button("Stop Git Buddy", ImVec2(200, 40))) {
                g_state.termination_status = false;
                g_state.automation_running = false;
                std::cout << "\n[GUI] Stop request sent to automation thread...\n";
            }
        } else {
            if (ImGui::Button("Initialize & Run", ImVec2(200, 40))) {
                bool any_enabled = (g_state.settings[0] == "1" || g_state.settings[2] == "1" || g_state.settings[5] == "1");
                
                if (!any_enabled) {
                    std::cout << "[GUI] Error: No automation (Push, Pull, or LCG) enabled in Settings tab.\n";
                } else if (!CMD::Is_Git_Initialized() && g_state.settings[5] == "0") {
                    std::cout << "[GUI] Error: Git is not initialized. Please configure Github first.\n";
                } else if (g_state.settings[0] == "1" && (g_state.settings[8].empty() || g_state.settings[8] == "Select Branch" || g_state.settings[8] == "0")) {
                    std::cout << "[GUI] Error: A branch must be selected for auto-push.\n";
                } else if (g_state.settings[2] == "1" && g_state.settings[9].empty()) {
                    std::cout << "[GUI] Error: A valid branch must be set for auto-pull.\n";
                } else {
                    g_state.termination_status = true;
                    g_state.automation_running = true;
                    
                    std::thread auto_thread([&]() {
                        std::cout << "[GUI] Starting Automation Thread...\n";
                        
                        if (g_state.settings[5] == "1" && g_state.settings[4] == "0" && g_state.settings[0] == "0") {
                            std::cout << "[GUI] Mode: Local Copy Generation (Standalone)\n";
                            Automation::LCG_Thread(g_state.settings, "main", 0, std::ref(g_state.termination_status));
                        } else {
                            std::cout << "[GUI] Mode: Git Auto Sync (Push/Pull)\n";
                            if (g_state.settings[5] == "1" && g_state.settings[4] == "0") {
                                std::thread lcg_t([](std::vector<std::string> s, std::atomic<bool>& t) {
                                    Automation::LCG_Thread(s, "main", 0, t);
                                }, g_state.settings, std::ref(g_state.termination_status));
                                lcg_t.detach();
                            }
                            Automation::Git_Auto_Sync(g_state.settings, std::ref(g_state.termination_status), 0, "main");
                        }
                        
                        g_state.automation_running = false;
                        std::cout << "[GUI] Automation Thread finished.\n";
                    });
                    auto_thread.detach();
                }
            }
        }

        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::SetCursorPosX(40);
        ImGui::Text("Terminal Logs:");
        
        ImGui::SetCursorPosX(40);
        ImGui::PushStyleColor(ImGuiCol_ChildBg, ImVec4(0.05f, 0.05f, 0.05f, 1.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 4.0f);
        
        float footer_height_to_reserve = ImGui::GetStyle().ItemSpacing.y + ImGui::GetFrameHeightWithSpacing() + 40; 
        if (ImGui::BeginChild("LogRegion", ImVec2(-40, -footer_height_to_reserve), true, ImGuiWindowFlags_HorizontalScrollbar)) {
            std::lock_guard<std::mutex> lock(g_state.log_mutex);
            ImGui::TextUnformatted(g_state.console_logs.c_str());
            if (ImGui::GetScrollY() >= ImGui::GetScrollMaxY())
                ImGui::SetScrollHereY(1.0f);
        }
        ImGui::EndChild();
        ImGui::PopStyleVar();
        ImGui::PopStyleColor();

        // CLI Command Input
        static char cli_cmd_buf[256] = "";
        ImGui::SetCursorPosX(40);
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 140);
        if (ImGui::InputText("##cli_input", cli_cmd_buf, 256, ImGuiInputTextFlags_EnterReturnsTrue)) {
            if (strlen(cli_cmd_buf) > 0) {
                std::string cmd = cli_cmd_buf;
                std::cout << ">> " << cmd << "\n";
                std::thread t([cmd]() {
                    CMD::Execute_CLI_Command(cmd);
                });
                t.detach();
                cli_cmd_buf[0] = '\0';
            }
        }
        ImGui::SameLine();
        if (ImGui::Button("Execute", ImVec2(80, 0))) {
            if (strlen(cli_cmd_buf) > 0) {
                std::string cmd = cli_cmd_buf;
                std::cout << ">> " << cmd << "\n";
                std::thread t([cmd]() {
                    CMD::Execute_CLI_Command(cmd);
                });
                t.detach();
                cli_cmd_buf[0] = '\0';
            }
        }

    } else if (g_state.selected_view == 1) {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(1.8f);
        ImGui::TextUnformatted("Repo Parser");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::SetCursorPosX(60);
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(15, 15));

        ImGui::Text("1: Enter Repository's Name:"); ImGui::SameLine(400);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##rpname", g_state.rp_name, 256);

        ImGui::Text("2: Provide Owner Username:"); ImGui::SameLine(400);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##rpowner", g_state.rp_owner, 256);

        ImGui::Text("3: Directory for checkout:"); ImGui::SameLine(400);
        if (ImGui::Button("Choose Directory##rp")) {
            OpenDirectoryDialog(g_state.rp_checkout_dir);
        }
        ImGui::SameLine(); ImGui::Text("%s", g_state.rp_checkout_dir.c_str());

        ImGui::Text("4: File/Folder to extract:"); ImGui::SameLine(400);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##rpextract", g_state.rp_extract, 256);

        ImGui::Text("5: Branch name:"); ImGui::SameLine(400);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##rpbranch", g_state.rp_branch, 256);

        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        if (ImGui::Button("Run Parser", ImVec2(150, 40))) {
            std::vector<std::string> creds = { g_state.rp_name, g_state.rp_owner, g_state.rp_checkout_dir, g_state.rp_extract, g_state.rp_branch };
            std::thread t([creds]() {
                Sparsing::Initialize_Data_Sparser(creds);
            });
            t.detach();
            g_state.selected_view = 0; // Switch to logs
        }
        
        ImGui::PopStyleVar();
        ImGui::EndGroup();

    } else if (g_state.selected_view == 3) { // Configure Github View
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(1.8f);
        ImGui::TextUnformatted("Configure Github");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::SetCursorPosX(60);
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(15, 15));

        ImGui::Text("GitHub Username:"); ImGui::SameLine(300);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##gcuser", g_state.gc_username, 128);

        ImGui::Text("GitHub E-mail:"); ImGui::SameLine(300);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##gcmail", g_state.gc_email, 128);

        ImGui::Text("Repository Name:"); ImGui::SameLine(300);
        ImGui::SetNextItemWidth(300); ImGui::InputText("##gcrepo", g_state.gc_repo, 128);

        ImGui::Text("Classic Token:"); ImGui::SameLine(300);
        ImGui::SetNextItemWidth(300); 
        ImGui::InputTextWithHint("##gctoken", "Type 'none' for public repos", g_state.gc_token, 128, ImGuiInputTextFlags_Password);

        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        if (ImGui::Button("Configure & Pull", ImVec2(200, 40))) {
            std::vector<std::string> creds = { g_state.gc_username, g_state.gc_email, g_state.gc_repo, g_state.gc_token };
            std::thread t([creds]() {
                Configuration::Configure_Github(creds);
            });
            t.detach();
            g_state.selected_view = 0; // Switch to logs
        }

        ImGui::PopStyleVar();
        ImGui::EndGroup();

    } else if (g_state.selected_view == 4) {
        // ===== AI FEATURES VIEW =====
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(1.8f);
        ImGui::TextUnformatted("🤖 AI-Powered Features");
        ImGui::SetWindowFontScale(1.0f);
        
        ImGui::Dummy(ImVec2(0.0f, 20.0f));
        ImGui::SetCursorPosX(60);
        ImGui::BeginGroup();
        ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(15, 15));
        
        // ===== SECTION 1: API KEY CONFIGURATION =====
        ImGui::SetWindowFontScale(1.4f);
        ImGui::TextUnformatted("📌 1. Configure Gemini API");
        ImGui::SetWindowFontScale(1.0f);
        
        ImGui::TextWrapped("Get your FREE API key at: https://ai.google.dev/");
        ImGui::Dummy(ImVec2(0.0f, 5.0f));
        
        ImGui::SetNextItemWidth(400);
        if (ImGui::InputTextWithHint("##aikey", "Paste Gemini API Key here (free tier)", 
            g_state.ai_api_key, sizeof(g_state.ai_api_key), 
            ImGuiInputTextFlags_Password))
        {
            // Validate API key format (starts with AIza)
            if (strlen(g_state.ai_api_key) > 30 && strncmp(g_state.ai_api_key, "AIza", 4) == 0) {
                ImGui::SameLine();
                ImGui::TextColored(ImVec4(0, 1, 0, 1), "✓ Valid format");
            }
        }
        
        ImGui::SameLine();
        if (ImGui::Button("Save Key", ImVec2(100, 0)))
        {
            if (strlen(g_state.ai_api_key) < 30) {
                g_state.ai_status_message = "✗ API key is too short!";
            } else if (strncmp(g_state.ai_api_key, "AIza", 4) != 0) {
                g_state.ai_status_message = "✗ API key should start with 'AIza'";
            } else {
                AISettings::Initialize();
                if (AISettings::SetGeminiApiKey(g_state.ai_api_key))
                {
                    if (AIIntegrationService::Initialize(g_state.ai_api_key))
                    {
                        g_state.ai_status_message = "✓ API Key saved and verified!";
                        g_state.ai_initialized = true;
                        std::cout << "[GUI] AI initialized successfully!\n";
                    }
                    else
                    {
                        g_state.ai_status_message = "✗ Failed to initialize AI service.";
                    }
                }
            }
        }
        
        if (!g_state.ai_status_message.empty())
        {
            // Detect if this is an error (contains [ERROR] or is specifically flagged)
            bool is_error = (g_state.ai_status_message.find("[ERROR]") != std::string::npos || g_state.ai_status_is_error);
            bool is_pending = (g_state.ai_status_message.find("\xE2\x8C\x9B") != std::string::npos);
            bool is_success = !is_error && !is_pending;

            ImVec4 color = is_success ? ImVec4(0.0f, 1.0f, 0.4f, 1.0f) 
                         : is_pending ? ImVec4(1.0f, 0.85f, 0.0f, 1.0f) 
                                      : ImVec4(1.0f, 0.3f, 0.3f, 1.0f);
            
            ImGui::PushStyleColor(ImGuiCol_Text, color);
            ImGui::TextWrapped("%s", g_state.ai_status_message.c_str());
            ImGui::PopStyleColor();

            ImGui::SameLine();
            if (ImGui::SmallButton(is_error ? "Dismiss Error" : "Clear Status")) {
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.ai_status_message = "";
                g_state.ai_status_is_error = false;
            }
            
            if (is_success && g_state.ai_status_message != g_state.ai_status_prev) {
                g_state.ai_status_prev = g_state.ai_status_message;
            }
        }
        
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.0f, 10.0f));
        
        // ===== SECTION 2: COMMIT MESSAGE GENERATION =====
        ImGui::SetWindowFontScale(1.4f);
        ImGui::TextUnformatted("💬 2. Generate Commit Message");
        ImGui::SetWindowFontScale(1.0f);
        
        ImGui::TextWrapped("Automatically generates professional commit messages based on your changes.");
        ImGui::Dummy(ImVec2(0.0f, 5.0f));
        
        if (ImGui::Button("✨ Generate Commit Message (AI)", ImVec2(250, 35)))
        {
            if (!AIIntegrationService::IsInitialized())
            {
                g_state.ai_status_message = "✗ Please configure API key first!";
            }
            else if (!AIIntegrationService::CheckInternetConnection())
            {
                g_state.ai_status_message = "✗ No internet connection available.";
            }
            else
            {
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_status_message = "\xE2\x8C\x9B Generating commit message...";
                    g_state.ai_operation_running = true;
                }
                
                std::thread([&]() {
                    std::string commit_msg = AIIntegrationService::GenerateCommitMessage(g_state.current_branch);
                    
                    {
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        strncpy_s(g_state.commit_message_buf, sizeof(g_state.commit_message_buf), 
                            commit_msg.c_str(), sizeof(g_state.commit_message_buf) - 1);
                        
                        if (commit_msg.find("[ERROR]") == std::string::npos &&
                            commit_msg.find("[INFO]") == std::string::npos)
                        {
                            g_state.ai_status_message = "\xE2\x9C\x93 Commit message generated! Check the message field.";
                        }
                        else
                        {
                            g_state.ai_status_message = commit_msg;
                        }
                        g_state.ai_operation_running = false;
                    }
                }).detach();
            }
        }
        
        if (g_state.ai_operation_running) {
            ImGui::SameLine();
            ImGui::TextColored(ImVec4(1, 1, 0, 1), "(Processing...)");
        }
        
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0.0f, 10.0f));
        
        // ===== SECTION 3: DOCUMENTATION GENERATION =====
        ImGui::SetWindowFontScale(1.4f);
        ImGui::TextUnformatted("📖 3. Generate Documentation");
        ImGui::SetWindowFontScale(1.0f);
        
        ImGui::TextWrapped("Create comprehensive documentation for your code.");
        ImGui::Dummy(ImVec2(0.0f, 5.0f));
        
        ImGui::RadioButton("Full Program Documentation##doc1", &g_state.doc_generation_type, 0);
        ImGui::RadioButton("Commit Changes Documentation##doc2", &g_state.doc_generation_type, 1);
        ImGui::RadioButton("Staged Changes Documentation##doc3", &g_state.doc_generation_type, 2);
        
        ImGui::Dummy(ImVec2(0.0f, 10.0f));
        
        // ===== FULL PROGRAM DOCUMENTATION =====
        if (g_state.doc_generation_type == 0)
        {
            ImGui::Text("File to Analyze:");
            ImGui::SetNextItemWidth(350);
            ImGui::InputText("##targetfile", g_state.target_file, sizeof(g_state.target_file));
            ImGui::SameLine();
            if (ImGui::Button("Browse...##in"))
            {
                IFileDialog* pfd = nullptr;
                if (SUCCEEDED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd))))
                {
                    if (SUCCEEDED(pfd->Show(nullptr)))
                    {
                        IShellItem* psi = nullptr;
                        if (SUCCEEDED(pfd->GetResult(&psi)))
                        {
                            PWSTR pszPath = nullptr;
                            if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &pszPath)))
                            {
                                std::wstring ws(pszPath);
                                std::string path(ws.begin(), ws.end());
                                strncpy_s(g_state.target_file, sizeof(g_state.target_file), path.c_str(), sizeof(g_state.target_file) - 1);
                                CoTaskMemFree(pszPath);
                            }
                            psi->Release();
                        }
                    }
                    pfd->Release();
                }
            }

            ImGui::Text("Save Documentation To:");
            ImGui::SetNextItemWidth(350);
            ImGui::InputText("##savepath", g_state.doc_save_path, sizeof(g_state.doc_save_path));
            ImGui::SameLine();
            if (ImGui::Button("Choose...##out"))
            {
                IFileDialog* pfd = nullptr;
                if (SUCCEEDED(CoCreateInstance(CLSID_FileSaveDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&pfd))))
                {
                    COMDLG_FILTERSPEC fileTypes[] = { { L"Markdown Files", L"*.md" }, { L"All Files", L"*.*" } };
                    pfd->SetFileTypes(2, fileTypes);
                    pfd->SetDefaultExtension(L"md");
                    if (SUCCEEDED(pfd->Show(nullptr)))
                    {
                        IShellItem* psi = nullptr;
                        if (SUCCEEDED(pfd->GetResult(&psi)))
                        {
                            PWSTR pszPath = nullptr;
                            if (SUCCEEDED(psi->GetDisplayName(SIGDN_FILESYSPATH, &pszPath)))
                            {
                                std::wstring ws(pszPath);
                                std::string path(ws.begin(), ws.end());
                                strncpy_s(g_state.doc_save_path, sizeof(g_state.doc_save_path), path.c_str(), sizeof(g_state.doc_save_path) - 1);
                                CoTaskMemFree(pszPath);
                            }
                            psi->Release();
                        }
                    }
                    pfd->Release();
                }
            }
            
            if (ImGui::Button("\xF0\x9F\x93\x84 Generate Full Documentation", ImVec2(280, 35)))
            {
                if (!g_state.target_file[0])
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_status_message = "[ERROR] Please specify a target file to analyze!";
                    g_state.ai_status_is_error = true;
                }
                else if (!AIIntegrationService::IsInitialized())
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_status_message = "[ERROR] Please configure API key first!";
                    g_state.ai_status_is_error = true;
                }
                else
                {
                    {
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        g_state.ai_operation_running = true;
                        g_state.ai_status_message = "\xE2\x8C\x9B Generating documentation for " + std::string(g_state.target_file) + "...";
                        g_state.ai_status_is_error = false;
                    }
                    
                    std::thread([&]() {
                        DocumentationOptions opts;
                        opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
                        opts.target_file = g_state.target_file;
                        
                        std::string doc = AIIntegrationService::GenerateDocumentation(opts);
                        
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        std::string out_file = g_state.doc_save_path[0] ? g_state.doc_save_path : "Documentation_Full.md";
                        if (AIIntegrationService::SaveToFile(doc, out_file))
                        {
                            g_state.generated_doc_preview = doc.substr(0, 300) + "...\n\n[Full documentation saved to: " + out_file + "]";
                            g_state.ai_status_message = "\xE2\x9C\x93 Documentation saved to " + out_file;
                            g_state.ai_status_is_error = false;
                        }
                        else
                        {
                            g_state.ai_status_message = "[ERROR] Failed to save documentation to " + out_file;
                            g_state.ai_status_is_error = true;
                        }
                        g_state.ai_operation_running = false;
                    }).detach();
                }
            }
        }
        // ===== COMMIT CHANGES DOCUMENTATION =====
        else if (g_state.doc_generation_type == 1)
        {
            ImGui::Text("Enter commit hash (7+ chars):");
            ImGui::SetNextItemWidth(300);
            ImGui::InputText("##commithash", g_state.commit_hash, sizeof(g_state.commit_hash));
            
            if (ImGui::Button("\xF0\x9F\x93\x9D Generate Commit Documentation", ImVec2(260, 35)))
            {
                if (!g_state.commit_hash[0])
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_status_message = "\xE2\x9C\x97 Please enter a commit hash!";
                }
                else if (!AIIntegrationService::IsInitialized())
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_status_message = "\xE2\x9C\x97 Please configure API key first!";
                }
                else
                {
                    {
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        g_state.ai_operation_running = true;
                        g_state.ai_status_message = "\xE2\x8C\x9B Generating documentation...";
                    }
                    
                    std::thread([&]() {
                        DocumentationOptions opts;
                        opts.type = DocumentationOptions::DocType::COMMIT_CHANGES;
                        opts.commit_hash = g_state.commit_hash;
                        
                        std::string doc = AIIntegrationService::GenerateDocumentation(opts);
                        
                        std::string filename = "Documentation_Commit_" + 
                            std::string(g_state.commit_hash).substr(0, 7) + ".md";
                        
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        if (AIIntegrationService::SaveToFile(doc, filename))
                        {
                            g_state.generated_doc_preview = doc.substr(0, 300) + "...\n\n[Full documentation saved to: " + filename + "]";
                            g_state.ai_status_message = "\xE2\x9C\x93 Documentation generated and saved!";
                        }
                        else
                        {
                            g_state.ai_status_message = "\xE2\x9C\x97 Failed to save documentation.";
                        }
                        g_state.ai_operation_running = false;
                    }).detach();
                }
            }
        }
        // ===== STAGED CHANGES DOCUMENTATION =====
        else if (g_state.doc_generation_type == 2)
        {
            ImGui::TextWrapped("Analyzes all your currently staged git changes and generates documentation.");
            if (ImGui::Button("\xF0\x9F\x9A\x80 Generate Staged Changes Documentation", ImVec2(270, 35)))
            {
                if (!AIIntegrationService::IsInitialized())
                {
                    std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                    g_state.ai_status_message = "\xE2\x9C\x97 Please configure API key first!";
                }
                else
                {
                    {
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        g_state.ai_operation_running = true;
                        g_state.ai_status_message = "\xE2\x8C\x9B Generating documentation...";
                    }
                    
                    std::thread([&]() {
                        DocumentationOptions opts;
                        opts.type = DocumentationOptions::DocType::STAGED_CHANGES;
                        
                        std::string doc = AIIntegrationService::GenerateDocumentation(opts);
                        
                        std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                        if (AIIntegrationService::SaveToFile(doc, "Documentation_Staged_Changes.md"))
                        {
                            g_state.generated_doc_preview = doc.substr(0, 300) + "...\n\n[Full documentation saved to: Documentation_Staged_Changes.md]";
                            g_state.ai_status_message = "\xE2\x9C\x93 Documentation generated and saved!";
                        }
                        else
                        {
                            g_state.ai_status_message = "\xE2\x9C\x97 Failed to save documentation.";
                        }
                        g_state.ai_operation_running = false;
                    }).detach();
                }
            }
        }
        
        // Show preview if available
        if (!g_state.generated_doc_preview.empty())
        {
            ImGui::Dummy(ImVec2(0.0f, 10.0f));
            ImGui::TextWrapped("📋 Preview:");
            ImGui::TextWrapped("%s", g_state.generated_doc_preview.c_str());
        }
        
        ImGui::PopStyleVar();
        ImGui::EndGroup();
    }
    
    ImGui::PopStyleVar(); // Pop Alpha
}

// ============================================================================
// Bottom Commit Panel
// ============================================================================

void RenderCommitPanel() {
    ImGui::BeginChild("CommitPanel", ImVec2(0, 130), true);

    // Summary
    ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 4);
    ImGui::InputTextWithHint("##summary", "Summary (required)",
        g_state.commit_summary, sizeof(g_state.commit_summary));

    // Description
    ImGui::InputTextMultiline("##description", g_state.commit_description,
        sizeof(g_state.commit_description),
        ImVec2(-FLT_MIN, 60));

    ImGui::PopStyleVar();

    ImGui::EndChild();
}

// ============================================================================
// Right Sidebar (Co-authors and suggestions)
// ============================================================================

void RenderRightSidebar() {
    // Co-authors section
    ImGui::TextUnformatted("Co-Authors");
    ImGui::Separator();

    ImGui::PushStyleColor(ImGuiCol_Button, ImVec4(0.14f, 0.15f, 0.16f, 1));
    std::string coAuthorText = "@" + std::string(g_state.commit_summary);
    ImGui::Button(coAuthorText.c_str(), ImVec2(ImGui::GetContentRegionAvail().x, 0));
    ImGui::PopStyleColor();

    ImGui::Spacing();

    // Suggestions
    ImGui::TextUnformatted("Suggestions");
    ImGui::Separator();

    ImGui::TextDisabled("No suggestions available");
}

// ============================================================================
// Dialog Windows
// ============================================================================

void RenderDialogs() {
    // Clone Repository Dialog
    if (g_state.show_clone_dialog) {
        ImGui::OpenPopup("Clone Repository");
        g_state.show_clone_dialog = false;
    }

    if (ImGui::BeginPopupModal("Clone Repository", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Clone a repository from GitHub");
        ImGui::Spacing();
        ImGui::InputText("Repository URL", g_state.clone_url, sizeof(g_state.clone_url));
        ImGui::Spacing();

        if (ImGui::Button("Clone", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    // New Branch Dialog
    if (g_state.show_new_branch_dialog) {
        ImGui::OpenPopup("New Branch");
        g_state.show_new_branch_dialog = false;
    }

    if (ImGui::BeginPopupModal("New Branch", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        std::string branchText = "Create a new branch from " + g_state.current_branch;
        ImGui::Text("%s", branchText.c_str());
        ImGui::Spacing();
        ImGui::InputText("Branch name", g_state.new_branch_name, sizeof(g_state.new_branch_name));
        ImGui::Spacing();

        if (ImGui::Button("Create", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    // Settings Dialog
    if (g_state.show_settings_dialog) {
        ImGui::OpenPopup("Settings");
        g_state.show_settings_dialog = false;
    }

    if (ImGui::BeginPopupModal("Settings", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("Git Settings");
        ImGui::Separator();
        ImGui::InputText("User Name", g_state.user_name, sizeof(g_state.user_name));
        ImGui::InputText("Email", g_state.user_email, sizeof(g_state.user_email));
        ImGui::Spacing();

        if (ImGui::Button("Save", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::SameLine();
        if (ImGui::Button("Cancel", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }

    // Manage Remotes Dialog
    if (g_state.show_manage_remotes) {
        ImGui::OpenPopup("Manage Remotes");
        g_state.show_manage_remotes = false;
    }

    if (ImGui::BeginPopupModal("Manage Remotes", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::Text("origin: git@github.com:user/repo.git");
        ImGui::Separator();
        ImGui::InputText("Remote Name", g_state.remote_name, sizeof(g_state.remote_name));
        ImGui::InputText("Remote URL", g_state.remote_url, sizeof(g_state.remote_url));
        ImGui::Spacing();

        if (ImGui::Button("Add Remote", ImVec2(120, 0))) {}
        ImGui::SameLine();
        if (ImGui::Button("Close", ImVec2(120, 0))) {
            ImGui::CloseCurrentPopup();
        }
        ImGui::EndPopup();
    }
}

// ============================================================================
// Main UI Layout with Fixed Docking
// ============================================================================

void RenderMainUI() {
    // Main dock space window
    ImGuiWindowFlags window_flags = ImGuiWindowFlags_NoTitleBar |
        ImGuiWindowFlags_NoCollapse |
        ImGuiWindowFlags_NoResize |
        ImGuiWindowFlags_NoMove |
        ImGuiWindowFlags_NoBringToFrontOnFocus |
        ImGuiWindowFlags_NoNavFocus |
        ImGuiWindowFlags_MenuBar;

    const ImGuiViewport* viewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(viewport->WorkPos);
    ImGui::SetNextWindowSize(viewport->WorkSize);
    ImGui::SetNextWindowViewport(viewport->ID);

    ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
    ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));

    ImGui::Begin("GitHubDesktopClone", nullptr, window_flags);
    ImGui::PopStyleVar(3);

    // Render menu bar
    RenderMenuBar();

    // Create dock space
    ImGuiID dockspace_id = ImGui::GetID("MainDockSpace");
    ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), ImGuiDockNodeFlags_PassthruCentralNode);

    // Setup fixed docking layout
    static bool first_frame = true;
    if (first_frame) {
        first_frame = false;
        ImGui::DockBuilderRemoveNode(dockspace_id);
        ImGui::DockBuilderAddNode(dockspace_id, ImGuiDockNodeFlags_DockSpace | ImGuiDockNodeFlags_NoWindowMenuButton | ImGuiDockNodeFlags_NoCloseButton);
        ImGui::DockBuilderSetNodeSize(dockspace_id, viewport->WorkSize);

        // Create layout splits
        ImGuiID dock_top = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Up, 80.0f / viewport->WorkSize.y, nullptr, &dockspace_id);
        ImGuiID dock_left = ImGui::DockBuilderSplitNode(dockspace_id, ImGuiDir_Left, 0.28f, nullptr, &dockspace_id); // Increased slightly for nav width

        // Assign windows to docks
        ImGui::DockBuilderDockWindow("TopBar", dock_top);
        ImGui::DockBuilderDockWindow("ChangesSidebar", dock_left);
        ImGui::DockBuilderDockWindow("MainContent", dockspace_id);

        ImGui::DockBuilderFinish(dockspace_id);
    }

    ImGui::End();

    // Render all windows
    ImGui::Begin("TopBar", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoScrollbar);
    RenderTopBar();
    ImGui::End();

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.02f, 0.02f, 0.02f, 1.0f)); // Very dark background for left sidebar
    ImGui::Begin("ChangesSidebar", nullptr, ImGuiWindowFlags_NoTitleBar);
    RenderSidebarTabs();
    RenderChangesSidebar();
    ImGui::End();
    ImGui::PopStyleColor();

    ImGui::PushStyleColor(ImGuiCol_WindowBg, ImVec4(0.04f, 0.04f, 0.04f, 1.0f)); // Dark background for right content
    ImGui::Begin("MainContent", nullptr, ImGuiWindowFlags_NoTitleBar);
    RenderDiffViewer();
    ImGui::End();
    ImGui::PopStyleColor();

    RenderDialogs();
}

// ============================================================================
// DirectX 11 and Win32 Setup (Standard boilerplate)
// ============================================================================

static ID3D11Device* g_pd3dDevice = nullptr;
static ID3D11DeviceContext* g_pd3dDeviceContext = nullptr;
static IDXGISwapChain* g_pSwapChain = nullptr;
static bool g_SwapChainOccluded = false;
static UINT g_ResizeWidth = 0, g_ResizeHeight = 0;
static ID3D11RenderTargetView* g_mainRenderTargetView = nullptr;

bool CreateDeviceD3D(HWND hWnd) {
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
    const D3D_FEATURE_LEVEL featureLevelArray[2] = { D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_0 };
    HRESULT res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, createDeviceFlags,
        featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain,
        &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res == DXGI_ERROR_UNSUPPORTED)
        res = D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_WARP, nullptr, createDeviceFlags,
            featureLevelArray, 2, D3D11_SDK_VERSION, &sd, &g_pSwapChain,
            &g_pd3dDevice, &featureLevel, &g_pd3dDeviceContext);
    if (res != S_OK)
        return false;

    CreateRenderTarget();
    return true;
}

void CleanupDeviceD3D() {
    CleanupRenderTarget();
    if (g_pSwapChain) { g_pSwapChain->Release(); g_pSwapChain = nullptr; }
    if (g_pd3dDeviceContext) { g_pd3dDeviceContext->Release(); g_pd3dDeviceContext = nullptr; }
    if (g_pd3dDevice) { g_pd3dDevice->Release(); g_pd3dDevice = nullptr; }
}

void CreateRenderTarget() {
    ID3D11Texture2D* pBackBuffer;
    g_pSwapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));
    g_pd3dDevice->CreateRenderTargetView(pBackBuffer, nullptr, &g_mainRenderTargetView);
    pBackBuffer->Release();
}

void CleanupRenderTarget() {
    if (g_mainRenderTargetView) { g_mainRenderTargetView->Release(); g_mainRenderTargetView = nullptr; }
}

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

LRESULT WINAPI WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam))
        return true;

    switch (msg) {
    case WM_SIZE:
        if (wParam == SIZE_MINIMIZED)
            return 0;
        g_ResizeWidth = (UINT)LOWORD(lParam);
        g_ResizeHeight = (UINT)HIWORD(lParam);
        return 0;
    case WM_SYSCOMMAND:
        if ((wParam & 0xfff0) == SC_KEYMENU)
            return 0;
        break;
    case WM_DESTROY:
        ::PostQuitMessage(0);
        return 0;
    }
    return ::DefWindowProcW(hWnd, msg, wParam, lParam);
}

// ============================================================================
// Main Entry Point
// ============================================================================

int main()
{
    // Setup Pipe for stdout/stderr redirection to capture system() output
    int pipefds[2];
    if (_pipe(pipefds, 4096, _O_TEXT) != -1) {
        _dup2(pipefds[1], 1); // stdout
        _dup2(pipefds[1], 2); // stderr
        _close(pipefds[1]);

        std::thread([pipefds]() {
            char buf[1024];
            while (true) {
                int bytes = _read(pipefds[0], buf, sizeof(buf) - 1);
                if (bytes > 0) {
                    buf[bytes] = '\0';
                    std::lock_guard<std::mutex> lock(g_state.log_mutex);
                    g_state.console_logs += buf;
                }
            }
        }).detach();
    }

    string Choice;
    int Counter = 0;
    bool Loop = true;

    Installation::Ensure_Git_Installation();

    Settings::Create_Settings_File(g_state.settings, Loop);
    if (Loop)
    {
        Settings::Read_Settings_File(g_state.settings, Choice, Counter);
        strcpy_s(g_state.commit_message_buf, g_state.settings[3].c_str());
    }

    // ===== Initialize AI Services =====
    std::cout << "[Main] Initializing AI Services...\n";
    AISettings::Initialize();
    std::string saved_api_key = AISettings::GetGeminiApiKey();
    if (!saved_api_key.empty())
    {
        AIIntegrationService::Initialize(saved_api_key);
        strcpy_s(g_state.ai_api_key, sizeof(g_state.ai_api_key), saved_api_key.c_str());
        g_state.ai_initialized = true;
        std::cout << "[Main] ✓ AI Services initialized with saved API key\n";
    }
    else
    {
        std::cout << "[Main] AI Services ready (no API key found - please configure in AI Features tab)\n";
    }

    // Initialize COM for the File Explorer dialog
    HRESULT hr_com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED | COINIT_DISABLE_OLE1DDE);

    // Create application window
    //ImGui_ImplWin32_EnableDpiAwareness();
    WNDCLASSEXW wc = { sizeof(wc), CS_CLASSDC, WndProc, 0L, 0L, GetModuleHandle(nullptr), nullptr, nullptr, nullptr, nullptr, L"ImGui Example", nullptr };
    ::RegisterClassExW(&wc);
    HWND hwnd = ::CreateWindowW(wc.lpszClassName, L"Git Buddy", WS_OVERLAPPEDWINDOW, 100, 100, 1400, 900, nullptr, nullptr, wc.hInstance, nullptr);

    if (!CreateDeviceD3D(hwnd)) {
        CleanupDeviceD3D();
        ::UnregisterClassW(wc.lpszClassName, wc.hInstance);
        return 1;
    }

    ::ShowWindow(hwnd, SW_SHOWDEFAULT);
    ::UpdateWindow(hwnd);

    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
    io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
    
    // Setup Font with high DPI scaling configuration for crisp rendering
    ImFontConfig fontConfig;
    fontConfig.OversampleH = 4;
    fontConfig.OversampleV = 4;
    fontConfig.PixelSnapH = true;
    
    // Disable ImGui internal assertions on font failing to load
    fontConfig.RasterizerMultiply = 1.0f;
    io.Fonts->Flags |= ImFontAtlasFlags_NoBakedLines;

    float targetFontSize = 18.0f;
    ImFont* mainFont = nullptr;
    
    // Check files locally first before risking asserts! 
    FILE* fileTest = nullptr;
    fopen_s(&fileTest, "C:\\Windows\\Fonts\\Nunito-Regular.ttf", "rb");
    if (fileTest) {
        fclose(fileTest);
        mainFont = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\Nunito-Regular.ttf", targetFontSize, &fontConfig);
    }
    
    if (!mainFont) {
        fopen_s(&fileTest, "C:\\Windows\\Fonts\\segoeui.ttf", "rb");
        if (fileTest) {
            fclose(fileTest);
            mainFont = io.Fonts->AddFontFromFileTTF("C:\\Windows\\Fonts\\segoeui.ttf", targetFontSize, &fontConfig);
        }
    }
    
    if (!mainFont) {
        io.Fonts->AddFontDefault(&fontConfig);
    }

    // Modern Neon Cyan Theme
    ImGui::StyleColorsDark();
    ImGuiStyle& style = ImGui::GetStyle();
    style.WindowRounding = 8.0f;
    style.ChildRounding = 8.0f;
    style.FrameRounding = 6.0f;
    style.GrabRounding = 6.0f;
    style.PopupRounding = 8.0f;
    style.ScrollbarRounding = 12.0f;
    style.WindowPadding = ImVec2(15, 15);
    style.FramePadding = ImVec2(10, 8);
    style.ItemSpacing = ImVec2(12, 10);
    
    style.Colors[ImGuiCol_WindowBg] = ImVec4(0.03f, 0.03f, 0.05f, 1.00f);
    style.Colors[ImGuiCol_ChildBg] = ImVec4(0.05f, 0.05f, 0.07f, 1.00f);
    style.Colors[ImGuiCol_PopupBg] = ImVec4(0.07f, 0.07f, 0.09f, 0.98f);
    style.Colors[ImGuiCol_Border] = ImVec4(0.00f, 0.75f, 0.88f, 0.25f);
    style.Colors[ImGuiCol_FrameBg] = ImVec4(0.09f, 0.09f, 0.11f, 1.00f);
    style.Colors[ImGuiCol_FrameBgHovered] = ImVec4(0.12f, 0.12f, 0.15f, 1.00f);
    style.Colors[ImGuiCol_FrameBgActive] = ImVec4(0.15f, 0.15f, 0.20f, 1.00f);
    style.Colors[ImGuiCol_TitleBg] = ImVec4(0.03f, 0.03f, 0.05f, 1.00f);
    style.Colors[ImGuiCol_TitleBgActive] = ImVec4(0.03f, 0.03f, 0.05f, 1.00f);
    style.Colors[ImGuiCol_MenuBarBg] = ImVec4(0.05f, 0.05f, 0.07f, 1.00f);
    style.Colors[ImGuiCol_CheckMark] = ImVec4(0.00f, 0.75f, 0.88f, 1.00f);
    style.Colors[ImGuiCol_SliderGrab] = ImVec4(0.00f, 0.75f, 0.88f, 0.80f);
    style.Colors[ImGuiCol_SliderGrabActive] = ImVec4(0.00f, 0.75f, 0.88f, 1.00f);
    style.Colors[ImGuiCol_Button] = ImVec4(0.00f, 0.75f, 0.88f, 0.15f);
    style.Colors[ImGuiCol_ButtonHovered] = ImVec4(0.00f, 0.75f, 0.88f, 0.35f);
    style.Colors[ImGuiCol_ButtonActive] = ImVec4(0.00f, 0.75f, 0.88f, 0.55f);
    style.Colors[ImGuiCol_Header] = ImVec4(0.00f, 0.75f, 0.88f, 0.15f);
    style.Colors[ImGuiCol_HeaderHovered] = ImVec4(0.00f, 0.75f, 0.88f, 0.35f);
    style.Colors[ImGuiCol_HeaderActive] = ImVec4(0.00f, 0.75f, 0.88f, 0.55f);
    style.Colors[ImGuiCol_Text] = ImVec4(0.90f, 0.95f, 1.00f, 1.00f);
    style.Colors[ImGuiCol_Separator] = ImVec4(0.00f, 0.75f, 0.88f, 0.25f);

    ImGui_ImplWin32_Init(hwnd);
    ImGui_ImplDX11_Init(g_pd3dDevice, g_pd3dDeviceContext);

    ImVec4 clear_color = ImVec4(0.03f, 0.03f, 0.05f, 1.00f);
    bool done = false;

    while (!done) {
        MSG msg;
        while (::PeekMessage(&msg, nullptr, 0U, 0U, PM_REMOVE)) {
            ::TranslateMessage(&msg);
            ::DispatchMessage(&msg);
            if (msg.message == WM_QUIT)
                done = true;
        }
        if (done) break;

        // Animation Ticking
        float deltaTime = 1.0f / 60.0f; // Approx
        if (g_state.anim_timer < 1.0f) {
            g_state.anim_timer += deltaTime * 3.0f; 
            if (g_state.anim_timer > 1.0f) g_state.anim_timer = 1.0f;
        }
        g_state.sidebar_anim = 0.5f + 0.5f * sinf((float)ImGui::GetTime() * 2.5f); 

        if (g_SwapChainOccluded && g_pSwapChain->Present(0, DXGI_PRESENT_TEST) == DXGI_STATUS_OCCLUDED) {
            ::Sleep(10);
            continue;
        }
        g_SwapChainOccluded = false;

        if (g_ResizeWidth != 0 && g_ResizeHeight != 0) {
            CleanupRenderTarget();
            g_pSwapChain->ResizeBuffers(0, g_ResizeWidth, g_ResizeHeight, DXGI_FORMAT_UNKNOWN, 0);
            g_ResizeWidth = g_ResizeHeight = 0;
            CreateRenderTarget();
        }

        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        RenderMainUI();

        ImGui::Render();
        g_pd3dDeviceContext->OMSetRenderTargets(1, &g_mainRenderTargetView, nullptr);
        g_pd3dDeviceContext->ClearRenderTargetView(g_mainRenderTargetView, (float*)&clear_color);
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
            ImGui::UpdatePlatformWindows();
            ImGui::RenderPlatformWindowsDefault();
        }

        HRESULT hr = g_pSwapChain->Present(1, 0);
        g_SwapChainOccluded = (hr == DXGI_STATUS_OCCLUDED);
    }

    ImGui_ImplDX11_Shutdown();
    ImGui_ImplWin32_Shutdown();
    ImGui::DestroyContext();

    CleanupDeviceD3D();
    ::DestroyWindow(hwnd);
    ::UnregisterClassW(wc.lpszClassName, wc.hInstance);

    // Uninitialize COM
    if (SUCCEEDED(hr_com))
        CoUninitialize();

    return 0;
}