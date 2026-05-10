#pragma once

// This header shows how to integrate AI features into your existing GUI
// Include this and add the function calls shown below to your GuiMain.cpp

#include "AI_Services/AIIntegrationService.h"
#include "AI_Services/AISettings.h"
#include <string>

// Add these to your AppState struct:
/*
struct AppState {
    // ... existing code ...

    // AI Features
    char ai_api_key[512] = "";
    bool ai_initialized = false;
    std::string ai_status_message = "";

    // For documentation generation
    int doc_generation_type = 0; // 0=Full, 1=Commit, 2=Staged
    char target_file[256] = "";
    char commit_hash[256] = "";
    bool generating_doc = false;
    std::string generated_doc_preview = "";
};
*/

// Function to render AI Features Tab (add to your GUI)
inline void RenderAIFeaturesTab(/* AppState& g_state */)
{
    /*
    ImGui::SetCursorPos(ImVec2(40, 40));
    ImGui::SetWindowFontScale(1.8f);
    ImGui::TextUnformatted("AI-Powered Features");
    ImGui::SetWindowFontScale(1.0f);

    ImGui::Dummy(ImVec2(0.0f, 20.0f));
    ImGui::SetCursorPosX(60);
    ImGui::BeginGroup();
    ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(15, 15));

    // ===== API KEY CONFIGURATION =====
    ImGui::SetWindowFontScale(1.4f);
    ImGui::TextUnformatted("1. Configure Gemini API");
    ImGui::SetWindowFontScale(1.0f);

    ImGui::TextWrapped("Get free API key at: https://ai.google.dev/");
    ImGui::Dummy(ImVec2(0.0f, 5.0f));

    ImGui::SetNextItemWidth(400);
    if (ImGui::InputTextWithHint("##aikey", "Paste Gemini API Key here (free tier)", 
        g_state.ai_api_key, sizeof(g_state.ai_api_key), 
        ImGuiInputTextFlags_Password))
    {
        // Real-time validation could go here
    }

    ImGui::SameLine();
    if (ImGui::Button("Save API Key", ImVec2(120, 0)))
    {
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

    // Status indicator
    if (!g_state.ai_status_message.empty())
    {
        ImVec4 color = (g_state.ai_status_message[0] == '✓') ? 
            ImVec4(0, 1, 0, 1) : ImVec4(1, 0, 0, 1);
        ImGui::TextColored(color, "%s", g_state.ai_status_message.c_str());
    }

    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.0f, 10.0f));

    // ===== AUTO-COMMIT MESSAGE GENERATION =====
    ImGui::SetWindowFontScale(1.4f);
    ImGui::TextUnformatted("2. Generate Commit Message");
    ImGui::SetWindowFontScale(1.0f);

    ImGui::TextWrapped("Analyzes your file changes and generates a professional commit message using AI.");

    if (ImGui::Button("Generate Commit Message (AI)", ImVec2(200, 35)))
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

            std::thread([&]() {
                std::string commit_msg = AIIntegrationService::GenerateCommitMessage(
                    g_state.current_branch
                );

                // Update buffer with generated message
                strncpy_s(g_state.commit_message_buf, sizeof(g_state.commit_message_buf), 
                    commit_msg.c_str(), sizeof(g_state.commit_message_buf) - 1);

                if (commit_msg.find("[ERROR]") == std::string::npos &&
                    commit_msg.find("[INFO]") == std::string::npos)
                {
                    g_state.ai_status_message = "✓ Commit message generated!";
                }
                else
                {
                    g_state.ai_status_message = commit_msg;
                }
            }).detach();
        }
    }

    ImGui::Separator();
    ImGui::Dummy(ImVec2(0.0f, 10.0f));

    // ===== DOCUMENTATION GENERATION =====
    ImGui::SetWindowFontScale(1.4f);
    ImGui::TextUnformatted("3. Generate Documentation");
    ImGui::SetWindowFontScale(1.0f);

    ImGui::RadioButton("Full Program Documentation", &g_state.doc_generation_type, 0);
    ImGui::RadioButton("Commit Changes Documentation", &g_state.doc_generation_type, 1);
    ImGui::RadioButton("Staged Changes Documentation", &g_state.doc_generation_type, 2);

    ImGui::Dummy(ImVec2(0.0f, 10.0f));

    if (g_state.doc_generation_type == 0)
    {
        ImGui::Text("Target File:");
        ImGui::SetNextItemWidth(300);
        ImGui::InputText("##targetfile", g_state.target_file, sizeof(g_state.target_file));
        ImGui::SameLine();
        if (ImGui::Button("Browse...##file"))
        {
            // Implement file dialog
        }

        if (ImGui::Button("Generate Full Documentation", ImVec2(200, 35)))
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
                g_state.generating_doc = true;
                g_state.ai_status_message = "⌛ Generating documentation...";

                std::thread([&]() {
                    DocumentationOptions opts;
                    opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
                    opts.target_file = g_state.target_file;

                    std::string doc = AIIntegrationService::GenerateDocumentation(opts);

                    if (AIIntegrationService::SaveToFile(doc, "Documentation_Full.md"))
                    {
                        g_state.generated_doc_preview = doc.substr(0, 500) + "...\n(Full doc saved to: Documentation_Full.md)";
                        g_state.ai_status_message = "✓ Documentation generated and saved!";
                    }
                    else
                    {
                        g_state.ai_status_message = "✗ Failed to save documentation.";
                    }

                    g_state.generating_doc = false;
                }).detach();
            }
        }
    }
    else if (g_state.doc_generation_type == 1)
    {
        ImGui::Text("Commit Hash:");
        ImGui::SetNextItemWidth(300);
        ImGui::InputText("##commithash", g_state.commit_hash, sizeof(g_state.commit_hash));

        if (ImGui::Button("Generate Commit Documentation", ImVec2(200, 35)))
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
                g_state.generating_doc = true;
                g_state.ai_status_message = "⌛ Generating documentation...";

                std::thread([&]() {
                    DocumentationOptions opts;
                    opts.type = DocumentationOptions::DocType::COMMIT_CHANGES;
                    opts.commit_hash = g_state.commit_hash;

                    std::string doc = AIIntegrationService::GenerateDocumentation(opts);

                    if (AIIntegrationService::SaveToFile(doc, "Documentation_Commit_" + 
                        std::string(g_state.commit_hash).substr(0, 7) + ".md"))
                    {
                        g_state.generated_doc_preview = doc.substr(0, 500) + "...\n(Full doc saved)";
                        g_state.ai_status_message = "✓ Documentation generated and saved!";
                    }
                    else
                    {
                        g_state.ai_status_message = "✗ Failed to save documentation.";
                    }

                    g_state.generating_doc = false;
                }).detach();
            }
        }
    }
    else if (g_state.doc_generation_type == 2)
    {
        if (ImGui::Button("Generate Staged Changes Documentation", ImVec2(200, 35)))
        {
            if (!AIIntegrationService::IsInitialized())
            {
                g_state.ai_status_message = "✗ Please configure API key first!";
            }
            else
            {
                g_state.generating_doc = true;
                g_state.ai_status_message = "⌛ Generating documentation...";

                std::thread([&]() {
                    DocumentationOptions opts;
                    opts.type = DocumentationOptions::DocType::STAGED_CHANGES;

                    std::string doc = AIIntegrationService::GenerateDocumentation(opts);

                    if (AIIntegrationService::SaveToFile(doc, "Documentation_Staged_Changes.md"))
                    {
                        g_state.generated_doc_preview = doc.substr(0, 500) + "...\n(Full doc saved)";
                        g_state.ai_status_message = "✓ Documentation generated and saved!";
                    }
                    else
                    {
                        g_state.ai_status_message = "✗ Failed to save documentation.";
                    }

                    g_state.generating_doc = false;
                }).detach();
            }
        }
    }

    if (g_state.generating_doc)
    {
        ImGui::SameLine();
        ImGui::TextColored(ImVec4(1, 1, 0, 1), "(Processing...)");
    }

    if (!g_state.generated_doc_preview.empty())
    {
        ImGui::Dummy(ImVec2(0.0f, 10.0f));
        ImGui::TextWrapped("Preview:");
        ImGui::TextWrapped("%s", g_state.generated_doc_preview.c_str());
    }

    ImGui::PopStyleVar();
    ImGui::EndGroup();
    */
}

// Add this to your sidebar navigation function to create a new tab:
/*
    RenderNavButton("AI Features", 4);  // Add 4 as the new view ID
*/

// Then add to your RenderDiffViewer function:
/*
    else if (g_state.selected_view == 4) {
        RenderAIFeaturesTab();
    }
*/

// Initialize in main():
/*
    // After Settings::Create_Settings_File
    AISettings::Initialize();
    std::string saved_key = AISettings::GetGeminiApiKey();
    if (!saved_key.empty()) {
        AIIntegrationService::Initialize(saved_key);
        strcpy_s(g_state.ai_api_key, saved_key.c_str());
        g_state.ai_initialized = true;
    }
*/
