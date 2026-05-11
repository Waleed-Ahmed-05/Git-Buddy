#pragma once
#include "BaseView.h"
#include "../Core/AnalyticsService.h"
#include "../Core/SecurityScanner.h"
#include "../Core/Types.h"
#include <thread>

class IntelligenceView : public BaseView {
public:
    void Render() override {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0.8f, 0.4f, 1.0f, 1), "\xEE\xA4\xAB Repository Intelligence");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 10));
        ImGui::SetCursorPosX(40);
        ImGui::TextDisabled("Advanced analytics, security auditing, and risk assessment for your codebase.");

        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);

        if (ImGui::BeginTabBar("IntelligenceTabs")) {
            if (ImGui::BeginTabItem("Branch Health")) {
                RenderBranchHealth();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Hotspots & Risk")) {
                RenderHotspots();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Security Scanner")) {
                RenderSecurity();
                ImGui::EndTabItem();
            }
            if (ImGui::BeginTabItem("Command Simulator")) {
                RenderSimulator();
                ImGui::EndTabItem();
            }
            ImGui::EndTabBar();
        }
    }

private:
    char m_sim_cmd[256] = "git clean -fd";

    void RenderDescription(const char* title, const char* desc, const char* benefit) {
        ImGui::Dummy(ImVec2(0, 10));
        ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(0, 0.9f, 1, 1));
        ImGui::Text("\xEE\x9F\x94 %s", title);
        ImGui::PopStyleColor();
        ImGui::TextWrapped("%s", desc);
        ImGui::TextColored(ImVec4(0.5f, 0.8f, 0.5f, 1), "Why this helps: %s", benefit);
        ImGui::Separator();
        ImGui::Dummy(ImVec2(0, 10));
    }

    void RenderSimulator() {
        RenderDescription("Command Simulator (Dry Run)", 
            "Safely preview the results of potentially destructive Git commands (like clean or reset) without actually modifying your files.",
            "Prevents accidental data loss by showing exactly what files would be deleted or modified.");

        ImGui::SetNextItemWidth(400);
        ImGui::InputText("Command", m_sim_cmd, 256);
        
        bool loading = g_state.is_simulating;
        if (loading) ImGui::BeginDisabled();
        
        if (ImGui::Button(loading ? "Simulating... Please Wait" : "Run Simulation", ImVec2(240, 45))) {
            g_state.is_simulating = true;
            std::string cmd = m_sim_cmd;
            std::thread([cmd]() {
                auto output = SecurityScanner::SimulateCommand(cmd);
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.command_simulation_output = output;
                g_state.is_simulating = false;
            }).detach();
        }
        
        if (loading) ImGui::EndDisabled();

        if (!g_state.command_simulation_output.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            ImGui::Text("Simulation Output:");
            ImGui::BeginChild("SimOutput", ImVec2(ImGui::GetContentRegionAvail().x - 40, 200), true);
            ImGui::TextWrapped("%s", g_state.command_simulation_output.c_str());
            ImGui::EndChild();
            if (ImGui::Button("Clear Simulation Result")) g_state.command_simulation_output = "";
        }
    }

    void RenderBranchHealth() {
        RenderDescription("Branch Health Audit", 
            "Compares your current branch with the main/master branch to calculate merge readiness and potential friction.",
            "Identifies if you are too far behind or if your changes are likely to cause complex merge conflicts.");

        bool loading = g_state.is_analyzing_branch;
        if (loading) ImGui::BeginDisabled();

        if (ImGui::Button(loading ? "Analyzing Repository... " : "Run Health Audit", ImVec2(240, 45))) {
            g_state.is_analyzing_branch = true;
            std::string b = g_state.current_branch;
            std::thread([b]() {
                auto h = AnalyticsService::AnalyzeBranch(b);
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.current_branch_health = h;
                g_state.is_analyzing_branch = false;
                g_state.SetToast("Branch analysis complete.");
            }).detach();
        }

        if (loading) ImGui::EndDisabled();

        auto& h = g_state.current_branch_health;
        if (!h.name.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            ImGui::BeginChild("HealthStats", ImVec2(500, 150), true);
            ImGui::Text("Target Branch: %s", h.name.c_str());
            ImGui::Separator();
            ImGui::Columns(2, nullptr, false);
            ImGui::Text("Commits Ahead:");  ImGui::NextColumn(); ImGui::TextColored(ImVec4(0,1,0,1), "+%d", h.ahead); ImGui::NextColumn();
            ImGui::Text("Commits Behind:"); ImGui::NextColumn(); ImGui::TextColored(ImVec4(1,0,0,1), "-%d", h.behind); ImGui::NextColumn();
            ImGui::Columns(1);
            
            ImGui::Dummy(ImVec2(0, 10));
            ImGui::Text("Merge Conflict Risk:");
            ImGui::PushStyleColor(ImGuiCol_PlotHistogram, (ImVec4)ImVec4(h.conflict_probability, 1.0f - h.conflict_probability, 0.2f, 1.0f));
            ImGui::ProgressBar(h.conflict_probability, ImVec2(-1, 25), h.conflict_probability > 0.5f ? "High Risk" : "Stable");
            ImGui::PopStyleColor();
            ImGui::EndChild();
        }
    }

    void RenderHotspots() {
        RenderDescription("Technical Debt Hotspots", 
            "Scans your entire commit history to find files that are modified most frequently.",
            "Helps identify 'fragile' parts of the code that might need refactoring or better test coverage.");

        bool loading = g_state.is_finding_hotspots;
        if (loading) ImGui::BeginDisabled();

        if (ImGui::Button(loading ? "Scanning History..." : "Identify Hotspots", ImVec2(240, 45))) {
            g_state.is_finding_hotspots = true;
            std::thread([]() {
                auto hs = AnalyticsService::GetRepositoryHotspots();
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.hotspots = hs;
                g_state.is_finding_hotspots = false;
            }).detach();
        }

        if (loading) ImGui::EndDisabled();

        if (!g_state.hotspots.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            ImGui::Text("Most Modified Files (Risk Heatmap):");
            ImGui::BeginChild("HotspotList", ImVec2(ImGui::GetContentRegionAvail().x - 40, 300), true);
            for (auto& hs : g_state.hotspots) {
                ImGui::Text("%d commits", hs.commit_count);
                ImGui::SameLine(100);
                ImGui::Text("%s", hs.path.c_str());
                ImGui::SameLine(ImGui::GetContentRegionAvail().x - 170);
                ImGui::PushStyleColor(ImGuiCol_PlotHistogram, (ImVec4)ImVec4(hs.risk_score, 0.5f, 1.0f - hs.risk_score, 1.0f));
                ImGui::ProgressBar(hs.risk_score, ImVec2(150, 18), "");
                ImGui::PopStyleColor();
            }
            ImGui::EndChild();
        }
    }

    void RenderSecurity() {
        RenderDescription("Secret Leak Prevention", 
            "Automated scanning of all staged changes to detect API keys, tokens, or passwords before they are committed.",
            "Essential for preventing security breaches and keeping credentials out of public repositories.");

        bool loading = g_state.is_scanning_security;
        if (loading) ImGui::BeginDisabled();

        if (ImGui::Button(loading ? "Scanning Secrets..." : "Scan Staged Changes", ImVec2(240, 45))) {
            g_state.is_scanning_security = true;
            std::thread([]() {
                auto findings = SecurityScanner::ScanStagedChanges();
                std::lock_guard<std::mutex> lk(g_state.ai_mutex);
                g_state.security_findings = findings;
                g_state.is_scanning_security = false;
                if (findings.empty()) g_state.SetToast("No secrets found. Code is clean!");
            }).detach();
        }

        if (loading) ImGui::EndDisabled();

        if (!g_state.security_findings.empty()) {
            ImGui::Dummy(ImVec2(0, 20));
            ImGui::PushStyleColor(ImGuiCol_Text, ImVec4(1, 0.2f, 0.2f, 1));
            ImGui::Text("\xEE\x99\x92 CRITICAL: Security Findings (%zu)", g_state.security_findings.size());
            ImGui::PopStyleColor();
            ImGui::BeginChild("SecurityResults", ImVec2(ImGui::GetContentRegionAvail().x - 40, 300), true);
            for (auto& f : g_state.security_findings) {
                ImGui::Text("[%s] in %s", f.type.c_str(), f.file.c_str());
                ImGui::TextColored(ImVec4(0.7f, 0.7f, 0.7f, 1), "  Line %d: %s", f.line, f.snippet.c_str());
                ImGui::Dummy(ImVec2(0, 5));
            }
            ImGui::EndChild();
            if (ImGui::Button("Clear Audit Results")) g_state.security_findings.clear();
        }
    }
};
