#pragma once
#include "BaseView.h"
#include "../Core/DatabaseService.h"
#include <vector>
#include <string>

class LogView : public BaseView {
public:
    void Render() override {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "\xEE\x99\xA7 System Logs & History");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);

        if (ImGui::Button("Refresh Logs", ImVec2(150, 35))) {
            m_history = DatabaseService::GetHistory(100);
        }
        ImGui::SameLine();
        if (ImGui::Button("Clear History", ImVec2(150, 35))) {
            DatabaseService::ClearHistory();
            m_history.clear();
        }

        ImGui::Dummy(ImVec2(0, 10));
        ImGui::BeginChild("LogArea", ImVec2(ImGui::GetContentRegionAvail().x - 40, ImGui::GetContentRegionAvail().y - 40), true);
        
        if (ImGui::BeginTable("LogTable", 5, ImGuiTableFlags_RowBg | ImGuiTableFlags_Borders | ImGuiTableFlags_Resizable)) {
            ImGui::TableSetupColumn("ID", ImGuiTableColumnFlags_WidthFixed, 40);
            ImGui::TableSetupColumn("Timestamp", ImGuiTableColumnFlags_WidthFixed, 150);
            ImGui::TableSetupColumn("Command", ImGuiTableColumnFlags_WidthStretch);
            ImGui::TableSetupColumn("Branch", ImGuiTableColumnFlags_WidthFixed, 100);
            ImGui::TableSetupColumn("Backup", ImGuiTableColumnFlags_WidthFixed, 150);
            ImGui::TableHeadersRow();

            if (m_history.empty()) {
                m_history = DatabaseService::GetHistory(100);
            }

            for (const auto& entry : m_history) {
                ImGui::TableNextRow();
                ImGui::TableSetColumnIndex(0);
                ImGui::Text("%d", entry.id);
                ImGui::TableSetColumnIndex(1);
                ImGui::Text("%s", entry.timestamp.c_str());
                ImGui::TableSetColumnIndex(2);
                ImGui::TextWrapped("%s", entry.command.c_str());
                ImGui::TableSetColumnIndex(3);
                ImGui::Text("%s", entry.branch.c_str());
                ImGui::TableSetColumnIndex(4);
                if (!entry.snapshot_path.empty()) {
                    ImGui::TextColored(ImVec4(0, 1, 0, 1), "RESTORE AVAILABLE");
                    if (ImGui::IsItemHovered()) {
                        ImGui::SetTooltip("Snapshot: %s", entry.snapshot_path.c_str());
                    }
                } else {
                    ImGui::TextDisabled("None");
                }
            }
            ImGui::EndTable();
        }

        ImGui::EndChild();
    }

private:
    std::vector<HistoryEntry> m_history;
};
