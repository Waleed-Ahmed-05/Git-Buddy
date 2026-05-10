#pragma once
// IMPLEMENTATION GUIDE: How to integrate AI features into GuiMain.cpp

/*
================================================================================
STEP 1: ADD INCLUDES (at top of GuiMain.cpp)
================================================================================

#include "AI_Services/AIIntegrationService.h"
#include "AI_Services/AISettings.h"

================================================================================
STEP 2: UPDATE AppState STRUCT
================================================================================

struct AppState {
    // ... existing fields ...

    // ===== AI FEATURES =====
    char ai_api_key[512] = "";
    bool ai_initialized = false;
    std::string ai_status_message = "";
    float ai_operation_progress = 0.0f;
    bool ai_operation_running = false;

    // Documentation generation
    int doc_generation_type = 0; // 0=Full, 1=Commit, 2=Staged
    char target_file[256] = "";
    char commit_hash[256] = "";
    std::string generated_doc_preview = "";
};

================================================================================
STEP 3: UPDATE RenderSidebarTabs() - Add AI Features Tab
================================================================================

Replace the RenderSidebarTabs() function's nav buttons section with:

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
                g_state.anim_timer = 0.0f;
            }
        }

        if (selected) {
            ImVec2 p_min = ImGui::GetItemRectMin();
            ImVec2 p_max = ImGui::GetItemRectMax();
            draw_list->AddRectFilled(ImVec2(p_min.x - 2, p_min.y + 10), ImVec2(p_min.x + 2, p_max.y - 10), IM_COL32(0, 191, 225, 255), 2.0f);
        }

        ImGui::PopStyleColor(2);
        ImGui::PopStyleVar();
        ImGui::Spacing();
    };

    // ... existing nav buttons ...

    RenderNavButton("Start Git Buddy", 0);
    RenderNavButton("Use Repo Parser", 1);
    RenderNavButton("Settings", 2);
    RenderNavButton("AI Features", 4);  // <--- ADD THIS


================================================================================
STEP 4: ADD AI FEATURES RENDERING - Add to RenderDiffViewer()
================================================================================

Add this new section to RenderDiffViewer() function (after the other if/else if blocks):

    else if (g_state.selected_view == 4) {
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

        ImGui::TextWrapped("Get your FREE API key at: https://ai.google.dev/ (no credit card needed)");
        ImGui::Dummy(ImVec2(0.0f, 5.0f));

        ImGui::SetNextItemWidth(400);
        if (ImGui::InputTextWithHint("##aikey", "Paste Gemini API Key (free tier)", 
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
            } else {
                AISettings::Initialize();
                if (AISettings::SetGeminiApiKey(g_state.ai_api_key))
                {
                    if (AIIntegrationService::Initialize(g_state.ai_api_key))
                    {
                        g_state.ai_status_message = "✓ API Key saved and verified!";
                        g_state.ai_initialized = true;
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
            ImVec4 color = (g_state.ai_status_message[0] == '✓') ? 
                ImVec4(0, 1, 0, 1) : ImVec4(1, 0, 0, 1);
            ImGui::TextColored(color, "%s", g_state.ai_status_message.c_str());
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
                g_state.ai_status_message = "⌛ Generating commit message...";
                g_state.ai_operation_running = true;

                std::thread([&]() {
                    std::string commit_msg = AIIntegrationService::GenerateCommitMessage(g_state.current_branch);

                    strncpy_s(g_state.commit_message_buf, sizeof(g_state.commit_message_buf), 
                        commit_msg.c_str(), sizeof(g_state.commit_message_buf) - 1);

                    if (commit_msg.find("[ERROR]") == std::string::npos &&
                        commit_msg.find("[INFO]") == std::string::npos)
                    {
                        g_state.ai_status_message = "✓ Commit message generated! Check the message field below.";
                    }
                    else
                    {
                        g_state.ai_status_message = commit_msg;
                    }

                    g_state.ai_operation_running = false;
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
            ImGui::Text("Enter file path:");
            ImGui::SetNextItemWidth(300);
            ImGui::InputText("##targetfile", g_state.target_file, sizeof(g_state.target_file));
            ImGui::SameLine();
            if (ImGui::Button("...##browse_full"))
            {
                // You can implement a file browser here if needed
            }

            if (ImGui::Button("📄 Generate Full Documentation", ImVec2(250, 35)))
            {
                if (!g_state.target_file[0])
                {
                    g_state.ai_status_message = "✗ Please specify a target file!";
                }
                else if (!AIIntegrationService::IsInitialized())
                {
                    g_state.ai_status_message = "✗ Please configure API key first!";
                }
                else
                {
                    g_state.ai_operation_running = true;
                    g_state.ai_status_message = "⌛ Generating documentation...";

                    std::thread([&]() {
                        DocumentationOptions opts;
                        opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
                        opts.target_file = g_state.target_file;

                        std::string doc = AIIntegrationService::GenerateDocumentation(opts);

                        if (AIIntegrationService::SaveToFile(doc, "Documentation_Full.md"))
                        {
                            g_state.generated_doc_preview = doc.substr(0, 300) + "...\n\n[Full documentation saved to: Documentation_Full.md]";
                            g_state.ai_status_message = "✓ Documentation generated and saved!";
                        }
                        else
                        {
                            g_state.ai_status_message = "✗ Failed to save documentation.";
                        }

                        g_state.ai_operation_running = false;
                    }).detach();
                }
            }
        }
        // ===== COMMIT CHANGES DOCUMENTATION =====
        else if (g_state.doc_generation_type == 1)
        {
            ImGui::Text("Enter commit hash:");
            ImGui::SetNextItemWidth(300);
            ImGui::InputText("##commithash", g_state.commit_hash, sizeof(g_state.commit_hash));

            if (ImGui::Button("📝 Generate Commit Documentation", ImVec2(250, 35)))
            {
                if (!g_state.commit_hash[0])
                {
                    g_state.ai_status_message = "✗ Please enter a commit hash!";
                }
                else if (!AIIntegrationService::IsInitialized())
                {
                    g_state.ai_status_message = "✗ Please configure API key first!";
                }
                else
                {
                    g_state.ai_operation_running = true;
                    g_state.ai_status_message = "⌛ Generating documentation...";

                    std::thread([&]() {
                        DocumentationOptions opts;
                        opts.type = DocumentationOptions::DocType::COMMIT_CHANGES;
                        opts.commit_hash = g_state.commit_hash;

                        std::string doc = AIIntegrationService::GenerateDocumentation(opts);

                        std::string filename = "Documentation_Commit_" + 
                            std::string(g_state.commit_hash).substr(0, 7) + ".md";

                        if (AIIntegrationService::SaveToFile(doc, filename))
                        {
                            g_state.generated_doc_preview = doc.substr(0, 300) + "...\n\n[Full documentation saved to: " + filename + "]";
                            g_state.ai_status_message = "✓ Documentation generated and saved!";
                        }
                        else
                        {
                            g_state.ai_status_message = "✗ Failed to save documentation.";
                        }

                        g_state.ai_operation_running = false;
                    }).detach();
                }
            }
        }
        // ===== STAGED CHANGES DOCUMENTATION =====
        else if (g_state.doc_generation_type == 2)
        {
            if (ImGui::Button("🚀 Generate Staged Changes Documentation", ImVec2(250, 35)))
            {
                if (!AIIntegrationService::IsInitialized())
                {
                    g_state.ai_status_message = "✗ Please configure API key first!";
                }
                else
                {
                    g_state.ai_operation_running = true;
                    g_state.ai_status_message = "⌛ Generating documentation...";

                    std::thread([&]() {
                        DocumentationOptions opts;
                        opts.type = DocumentationOptions::DocType::STAGED_CHANGES;

                        std::string doc = AIIntegrationService::GenerateDocumentation(opts);

                        if (AIIntegrationService::SaveToFile(doc, "Documentation_Staged_Changes.md"))
                        {
                            g_state.generated_doc_preview = doc.substr(0, 300) + "...\n\n[Full documentation saved to: Documentation_Staged_Changes.md]";
                            g_state.ai_status_message = "✓ Documentation generated and saved!";
                        }
                        else
                        {
                            g_state.ai_status_message = "✗ Failed to save documentation.";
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


================================================================================
STEP 5: INITIALIZE IN main()
================================================================================

In your main() function, after Settings::Read_Settings_File():

    // Initialize AI Services
    AISettings::Initialize();
    std::string saved_api_key = AISettings::GetGeminiApiKey();
    if (!saved_api_key.empty())
    {
        AIIntegrationService::Initialize(saved_api_key);
        strcpy_s(g_state.ai_api_key, sizeof(g_state.ai_api_key), saved_api_key.c_str());
        g_state.ai_initialized = true;
    }


================================================================================
STEP 6: UPDATE CMakeLists.txt
================================================================================

See CMakeLists_AI_Enabled.txt for complete reference.

Key additions:
1. find_package(CURL REQUIRED)
2. find_package(nlohmann_json 3.2.0 QUIET)
3. Add AI_SERVICES_SOURCES to executable
4. target_link_libraries(GitBuddy PRIVATE CURL::libcurl)
5. Add AI_Services to target_include_directories


================================================================================
STEP 7: INSTALL DEPENDENCIES
================================================================================

Option A: Using vcpkg (RECOMMENDED)
    vcpkg install curl:x64-windows
    vcpkg install nlohmann-json:x64-windows
    vcpkg integrate install

Option B: Manual installation
    - Download CURL from: https://curl.se/download.html
    - Download nlohmann/json from: https://github.com/nlohmann/json/releases
    - Add to include paths in CMakeLists.txt


================================================================================
DONE!
================================================================================

Now you have:
✓ AI-powered commit message generation
✓ Full program documentation generation
✓ Commit-specific documentation
✓ Staged changes documentation
✓ Configuration UI in ImGui
✓ Error handling and status messages
✓ Threading support (non-blocking UI)

Test it out! Click the "AI Features" tab in your Git Buddy GUI.

For more details, see:
- AI_INTEGRATION_GUIDE.md (full setup guide)
- QUICK_REFERENCE.md (API reference)
- GuiIntegrationExample.h (code examples)

*/
