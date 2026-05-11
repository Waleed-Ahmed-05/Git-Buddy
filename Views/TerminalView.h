#pragma once
#include "BaseView.h"
#include <string>
#include <vector>

class TerminalView : public BaseView {
public:
    void Render() override {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0.7f, 1.0f, 0.3f, 1), "\xEE\x99\xA7 Integrated Terminal");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 30));
        ImGui::SetCursorPosX(40);

        ImGui::BeginChild("TerminalOutput", ImVec2(ImGui::GetContentRegionAvail().x - 40, ImGui::GetContentRegionAvail().y - 100), true);
        for (const auto& line : m_history) {
            if (line.first == 0) ImGui::TextColored(ImVec4(0, 1, 0, 1), "> %s", line.second.c_str());
            else ImGui::TextWrapped("%s", line.second.c_str());
        }
        if (m_scroll_to_bottom) {
            ImGui::SetScrollHereY(1.0f);
            m_scroll_to_bottom = false;
        }
        ImGui::EndChild();

        ImGui::SetCursorPosX(40);
        ImGui::SetNextItemWidth(ImGui::GetContentRegionAvail().x - 140);
        if (ImGui::InputText("##Command", m_input, 256, ImGuiInputTextFlags_EnterReturnsTrue)) {
            ExecuteCommand();
        }
        ImGui::SameLine();
        if (ImGui::Button("Execute", ImVec2(80, 0))) {
            ExecuteCommand();
        }
    }

private:
    char m_input[256] = "";
    std::vector<std::pair<int, std::string>> m_history; // 0 for cmd, 1 for output
    bool m_scroll_to_bottom = false;

    void ExecuteCommand() {
        if (strlen(m_input) == 0) return;

        std::string cmd = m_input;
        m_history.push_back({0, cmd});
        
        std::string full_cmd = cmd + " > .term_out.txt 2>&1";
        system(full_cmd.c_str());

        std::ifstream file(".term_out.txt");
        std::stringstream buffer;
        buffer << file.rdbuf();
        m_history.push_back({1, buffer.str()});
        file.close();
        system("del .term_out.txt >nul 2>&1");

        memset(m_input, 0, 256);
        m_scroll_to_bottom = true;
    }
};
