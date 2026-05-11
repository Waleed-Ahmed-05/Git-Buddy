#pragma once
#include "BaseView.h"
#include "../AI_Services/AIIntegrationService.h"
#include "../AI_Services/GeminiAI.h"
#include "../Utilities/FileUtil.h"
#include <thread>

class AIView : public BaseView {
public:
    void Render() override {
        // Main Title with Glow
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "\xE2\x9C\xA8 AI Intelligence Suite");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);
        
        if (ImGui::BeginTabBar("AITabs")) {
            if (ImGui::BeginTabItem("Configuration & Docs")) {
                RenderDocsTab();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Advanced Insights")) {
                RenderInsightsTab();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }

private:
    void RenderDocsTab() {
        ImGui::Dummy(ImVec2(0, 20));
        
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
        
        ImGui::Text("Source:");
        ImGui::SameLine(150);
        ImGui::RadioButton("File", &g_state.doc_generation_type, 0); ImGui::SameLine();
        ImGui::RadioButton("Commit", &g_state.doc_generation_type, 1); ImGui::SameLine();
        ImGui::RadioButton("Staged", &g_state.doc_generation_type, 2);

        ImGui::Dummy(ImVec2(0, 5));
        if (g_state.doc_generation_type == 0) {
            ImGui::SetNextItemWidth(450);
            ImGui::InputTextWithHint("##target", "Source File (e.g. main.cpp)", g_state.target_file, 256);
            ImGui::SameLine();
            if (ImGui::Button("Browse...")) {
                std::string file = FileUtil::PickFile("Source Files", "*.*", "Select Source for AI Analysis");
                if (!file.empty()) strcpy_s(g_state.target_file, file.c_str());
            }
        }
        
        if (g_state.doc_generation_type == 1) {
            ImGui::SetNextItemWidth(150);
            ImGui::InputTextWithHint("##hash", "Commit Hash", g_state.commit_hash, 256);
        }

        ImGui::Dummy(ImVec2(0, 5));
        ImGui::SetNextItemWidth(450);
        ImGui::InputTextWithHint("##savepath", "Output Path (README.md)", g_state.doc_save_path, 512);
        ImGui::SameLine();
        if (ImGui::Button("Output...")) {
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

        if (!g_state.generated_doc_preview.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            RenderCardHeader("Preview", "\xEE\xA4\xAF");
            ImGui::BeginChild("PreviewArea", ImVec2(ImGui::GetContentRegionAvail().x - 40, 300), true);
            ImGui::TextWrapped("%s", g_state.generated_doc_preview.c_str());
            ImGui::EndChild();
        }
    }

    void RenderInsightsTab() {
        ImGui::Dummy(ImVec2(0, 20));

        // PR Generation
        RenderCardHeader("Pull Request Generator", "\xEE\x99\x8E");
        ImGui::Indent(20);
        ImGui::Text("Generates a detailed PR description from staged changes.");
        if (ImGui::Button("Generate PR Description", ImVec2(250, 40)) && !g_state.ai_operation_running) {
            TriggerAction(GeminiAI::PromptType::PULL_REQUEST);
        }
        ImGui::Unindent(20);

        ImGui::Dummy(ImVec2(0, 20));

        // Code Review
        RenderCardHeader("AI Code Review", "\xEE\xA4\xAA");
        ImGui::Indent(20);
        ImGui::Text("Analyzes staged code for bugs, security, and style.");
        if (ImGui::Button("Run Code Review", ImVec2(250, 40)) && !g_state.ai_operation_running) {
            TriggerAction(GeminiAI::PromptType::CODE_REVIEW);
        }
        ImGui::Unindent(20);

        ImGui::Dummy(ImVec2(0, 20));

        // Repo Explainer
        RenderCardHeader("Repository Explainer", "\xEE\xA4\xA4");
        ImGui::Indent(20);
        ImGui::Text("Explains the entire repository architecture and entry points.");
        if (ImGui::Button("Explain Architecture", ImVec2(250, 40)) && !g_state.ai_operation_running) {
            TriggerAction(GeminiAI::PromptType::REPO_EXPLAINER);
        }
        ImGui::Unindent(20);

        ImGui::Dummy(ImVec2(0, 20));

        // Conflict Resolver
        RenderCardHeader("Merge Conflict Resolver", "\xEE\xA5\x8E");
        ImGui::Indent(20);
        ImGui::Text("Suggests resolutions for existing git merge conflicts.");
        if (ImGui::Button("Resolve Conflicts", ImVec2(250, 40)) && !g_state.ai_operation_running) {
            TriggerAction(GeminiAI::PromptType::MERGE_CONFLICT);
        }
        ImGui::Unindent(20);

        // Preview Area for Insights
        if (!g_state.ai_pr_description.empty() || !g_state.ai_code_review.empty() || !g_state.ai_repo_explanation.empty() || !g_state.ai_conflict_resolution.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            RenderCardHeader("Insight Preview", "\xEE\xA4\xAF");
            ImGui::BeginChild("InsightPreviewArea", ImVec2(ImGui::GetContentRegionAvail().x - 40, 400), true);
            
            if (!g_state.ai_pr_description.empty()) {
                ImGui::TextColored(ImVec4(0, 1, 0.5f, 1), "--- PULL REQUEST DESCRIPTION ---");
                ImGui::TextWrapped("%s", g_state.ai_pr_description.c_str());
            }
            if (!g_state.ai_code_review.empty()) {
                ImGui::Separator();
                ImGui::TextColored(ImVec4(1, 0.5f, 0, 1), "--- CODE REVIEW FINDINGS ---");
                ImGui::TextWrapped("%s", g_state.ai_code_review.c_str());
            }
            if (!g_state.ai_repo_explanation.empty()) {
                ImGui::Separator();
                ImGui::TextColored(ImVec4(0, 0.5f, 1, 1), "--- REPOSITORY ARCHITECTURE ---");
                ImGui::TextWrapped("%s", g_state.ai_repo_explanation.c_str());
            }
            if (!g_state.ai_conflict_resolution.empty()) {
                ImGui::Separator();
                ImGui::TextColored(ImVec4(1, 0.2f, 0.2f, 1), "--- MERGE CONFLICT RESOLUTION ---");
                ImGui::TextWrapped("%s", g_state.ai_conflict_resolution.c_str());
            }
            
            ImGui::EndChild();
            
            if (ImGui::Button("Clear Insights")) {
                g_state.ai_pr_description = "";
                g_state.ai_code_review = "";
                g_state.ai_repo_explanation = "";
                g_state.ai_conflict_resolution = "";
            }
        }
    }

    void RenderCardHeader(const char* title, const char* icon) {
        ImGui::SetWindowFontScale(1.3f);
        ImGui::TextColored(ImVec4(0, 0.75f, 0.88f, 1), "%s %s", icon, title);
        ImGui::SetWindowFontScale(1.0f);
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 5));
    }

    void TriggerAction(GeminiAI::PromptType type) {
        if (!g_state.ai_initialized) {
            g_state.SetToast("Please initialize AI first!");
            return;
        }

        g_state.ai_operation_running = true;
        g_state.SetToast("AI is thinking...");

        std::thread([type]() {
            std::string result;
            if (type == GeminiAI::PromptType::PULL_REQUEST) {
                result = AIIntegrationService::GeneratePullRequest();
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.ai_pr_description = result;
            } else if (type == GeminiAI::PromptType::CODE_REVIEW) {
                result = AIIntegrationService::PerformCodeReview();
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.ai_code_review = result;
            } else if (type == GeminiAI::PromptType::REPO_EXPLAINER) {
                result = AIIntegrationService::ExplainRepository();
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.ai_repo_explanation = result;
            } else if (type == GeminiAI::PromptType::MERGE_CONFLICT) {
                result = AIIntegrationService::ResolveConflicts();
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.ai_conflict_resolution = result;
            }
            g_state.ai_operation_running = false;
        }).detach();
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
