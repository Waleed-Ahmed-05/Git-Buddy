#pragma once
#include "BaseView.h"
#include "../AI_Services/AIIntegrationService.h"
#include "../Utilities/FileUtil.h"
#include <thread>

class AIView : public BaseView {
public:
    void Render() override {
        // Main Title with Glow
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "\xE2\x9C\xA8 AI Engine & Documentation");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);
        ImGui::BeginGroup();

        // 1. Configuration
        RenderCardHeader("1. AI Configuration", "\xEE\xA4\x9B");
        ImGui::Indent(20);
        ImGui::SetNextItemWidth(500);
        ImGui::InputTextWithHint("##apikey", "Enter Gemini API Key (e.g. AIza...)", g_state.ai_api_key, 512, ImGuiInputTextFlags_Password);
        ImGui::SameLine();
        if (ImGui::Button("Initialize AI", ImVec2(140, 0))) {
            if (strlen(g_state.ai_api_key) > 0) {
                AIIntegrationService::Initialize(g_state.ai_api_key);
                g_state.ai_initialized = true;
                g_state.SetToast("AI Engine Initialized!");
            } else {
                g_state.SetToast("Error: API Key cannot be empty");
            }
        }
        ImGui::Unindent(20);

        ImGui::Dummy(ImVec2(0, 20));

        // 2. Doc Generation
        RenderCardHeader("2. Documentation Forge", "\xEE\xA4\x97");
        ImGui::Indent(20);
        
        ImGui::Text("Generation Type:");
        ImGui::SameLine(150);
        ImGui::RadioButton("File", &g_state.doc_generation_type, 0); ImGui::SameLine();
        ImGui::RadioButton("Commit", &g_state.doc_generation_type, 1); ImGui::SameLine();
        ImGui::RadioButton("Staged", &g_state.doc_generation_type, 2);

        ImGui::Dummy(ImVec2(0, 5));
        ImGui::SetNextItemWidth(450);
        ImGui::InputTextWithHint("##target", "Source File (e.g. main.cpp)", g_state.target_file, 256);
        ImGui::SameLine();
        if (ImGui::Button("Browse File...")) {
            std::string file = FileUtil::PickFile("Source Files", "*.*", "Select Source for AI Analysis");
            if (!file.empty()) strcpy_s(g_state.target_file, file.c_str());
        }
        
        if (g_state.doc_generation_type == 1) {
            ImGui::SetNextItemWidth(150);
            ImGui::InputTextWithHint("##hash", "Commit Hash", g_state.commit_hash, 256);
        }

        ImGui::Dummy(ImVec2(0, 5));
        ImGui::SetNextItemWidth(450);
        ImGui::InputTextWithHint("##savepath", "Output Path (README.md)", g_state.doc_save_path, 512);
        ImGui::SameLine();
        if (ImGui::Button("Select Output...")) {
            std::string file = FileUtil::PickFile("Markdown Files", "*.md", "Choose where to save docs");
            if (!file.empty()) strcpy_s(g_state.doc_save_path, file.c_str());
        }
        
        ImGui::Dummy(ImVec2(0, 10));
        
        bool busy = g_state.ai_operation_running;
        if (busy) ImGui::BeginDisabled();
        if (ImGui::Button("Generate Documentation", ImVec2(220, 45))) {
            TriggerDocGen();
        }
        if (busy) ImGui::EndDisabled();

        ImGui::Unindent(20);

        // 3. Preview
        if (!g_state.generated_doc_preview.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            RenderCardHeader("Preview", "\xEE\xA4\xAF");
            ImGui::BeginChild("PreviewArea", ImVec2(ImGui::GetContentRegionAvail().x - 40, 250), true);
            ImGui::TextWrapped("%s", g_state.generated_doc_preview.c_str());
            ImGui::EndChild();
        }

        ImGui::EndGroup();
    }

private:
    void RenderCardHeader(const char* title, const char* icon) {
        ImGui::SetWindowFontScale(1.3f);
        ImGui::TextColored(ImVec4(0, 0.75f, 0.88f, 1), "%s %s", icon, title);
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 5));
    }

    void TriggerDocGen() {
        if (!g_state.ai_initialized) {
            g_state.SetToast("Please initialize AI first!");
            return;
        }

        g_state.ai_operation_running = true;
        g_state.SetToast("Generating documentation...");
        
        std::string target = g_state.target_file;
        std::string output = g_state.doc_save_path;
        int type = g_state.doc_generation_type;
        std::string hash = g_state.commit_hash;

        std::thread([target, output, type, hash]() {
            std::string result;
            DocumentationOptions opts;
            if (type == 0) {
                opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
                opts.target_file = target;
            } else if (type == 1) {
                opts.type = DocumentationOptions::DocType::COMMIT_CHANGES;
                opts.commit_hash = hash;
            } else {
                opts.type = DocumentationOptions::DocType::STAGED_CHANGES;
            }

            result = AIIntegrationService::GenerateDocumentation(opts);

            std::lock_guard<std::mutex> lk(g_state.ai_mutex);
            g_state.generated_doc_preview = result;
            
            if (result.find("[ERROR]") == std::string::npos && !output.empty()) {
                AIIntegrationService::SaveToFile(result, output);
                g_state.SetToast("Saved to " + output);
            }
            g_state.ai_operation_running = false;
        }).detach();
    }
};
