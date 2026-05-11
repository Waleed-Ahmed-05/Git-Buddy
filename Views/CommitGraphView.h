#pragma once
#include "BaseView.h"
#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <map>
#include <algorithm>

struct GraphCommit {
    std::string hash;
    std::string author;
    std::string date;
    std::string subject;
    int column = 0;
    std::vector<std::string> parent_hashes;
    std::vector<int> parent_indices;
    std::string branch_label;
    ImU32 color;
};

class CommitGraphView : public BaseView {
public:
    CommitGraphView() {
        m_colors = {
            IM_COL32(0, 191, 255, 255),   // Deep Sky Blue
            IM_COL32(255, 105, 180, 255), // Hot Pink
            IM_COL32(50, 205, 50, 255),   // Lime Green
            IM_COL32(255, 165, 0, 255),   // Orange
            IM_COL32(138, 43, 226, 255),  // Blue Violet
            IM_COL32(255, 69, 0, 255)     // Orange Red
        };
    }

    void Render() override {
        ImGui::SetCursorPos(ImVec2(40, 40));
        ImGui::SetWindowFontScale(2.0f);
        ImGui::TextColored(ImVec4(0, 0.9f, 1, 1), "\xEE\x99\xAF Interactive Commit Graph");
        ImGui::SetWindowFontScale(1.0f);

        ImGui::Dummy(ImVec2(0, 10));
        ImGui::SetCursorPosX(40);
        ImGui::TextDisabled("Visualizing branching history and merge points across the repository.");

        ImGui::Dummy(ImVec2(0, 20));
        ImGui::SetCursorPosX(40);

        if (ImGui::Button("Refresh History", ImVec2(160, 40))) {
            LoadCommits();
        }
        ImGui::SameLine();
        ImGui::TextDisabled("(Showing last 50 commits)");

        ImGui::Dummy(ImVec2(0, 10));
        
        // Main Graph Area
        ImGui::SetCursorPosX(40);
        ImGui::BeginChild("GraphContainer", ImVec2(ImGui::GetContentRegionAvail().x - 40, ImGui::GetContentRegionAvail().y - 40), true, ImGuiWindowFlags_HorizontalScrollbar);
        
        if (m_commits.empty()) {
            LoadCommits();
        }

        ImDrawList* draw_list = ImGui::GetWindowDrawList();
        ImVec2 cursor = ImGui::GetCursorScreenPos();
        
        float row_height = 50.0f;
        float col_width = 35.0f;
        float node_radius = 7.0f;
        float graph_x_offset = 120.0f; // Space for branch labels

        // 1. Draw connections (Lines) first so they are behind nodes
        for (size_t i = 0; i < m_commits.size(); i++) {
            ImVec2 p1 = ImVec2(cursor.x + graph_x_offset + m_commits[i].column * col_width, cursor.y + 25 + i * row_height);
            
            for (int p_idx : m_commits[i].parent_indices) {
                if (p_idx >= 0 && (size_t)p_idx < m_commits.size()) {
                    ImVec2 p2 = ImVec2(cursor.x + graph_x_offset + m_commits[p_idx].column * col_width, cursor.y + 25 + p_idx * row_height);
                    
                    // Bezier-like curve for "smooth" branching
                    ImVec2 cp1 = ImVec2(p1.x, p1.y + (p2.y - p1.y) * 0.5f);
                    ImVec2 cp2 = ImVec2(p2.x, p1.y + (p2.y - p1.y) * 0.5f);
                    draw_list->AddBezierCubic(p1, cp1, cp2, p2, m_commits[i].color, 3.0f);
                }
            }
        }

        // 2. Draw Nodes and Commit Text
        for (size_t i = 0; i < m_commits.size(); i++) {
            auto& c = m_commits[i];
            ImVec2 center = ImVec2(cursor.x + graph_x_offset + c.column * col_width, cursor.y + 25 + i * row_height);
            
            // Hover check for interactivity
            bool is_hovered = ImGui::IsMouseHoveringRect(ImVec2(center.x - 10, center.y - 10), ImVec2(center.x + 10, center.y + 10));
            float current_radius = is_hovered ? node_radius + 2.0f : node_radius;

            // Draw Node
            draw_list->AddCircleFilled(center, current_radius, c.color);
            draw_list->AddCircle(center, current_radius + 2.0f, IM_COL32(255, 255, 255, 150), 0, 2.0f);

            if (is_hovered) {
                ImGui::BeginTooltip();
                ImGui::TextColored(ImVec4(0, 1, 1, 1), "Commit: %s", c.hash.c_str());
                ImGui::Text("Author: %s", c.author.c_str());
                ImGui::Text("Date: %s", c.date.c_str());
                ImGui::Separator();
                ImGui::TextWrapped("%s", c.subject.c_str());
                ImGui::EndTooltip();
            }

            // Branch Labels (only if they exist)
            if (!c.branch_label.empty()) {
                ImVec2 label_size = ImGui::CalcTextSize(c.branch_label.c_str());
                ImVec2 label_pos = ImVec2(cursor.x + 10, center.y - label_size.y/2);
                
                draw_list->AddRectFilled(ImVec2(label_pos.x - 5, label_pos.y - 2), 
                                         ImVec2(label_pos.x + label_size.x + 5, label_pos.y + label_size.y + 2), 
                                         c.color, 5.0f);
                draw_list->AddText(label_pos, IM_COL32(0, 0, 0, 255), c.branch_label.c_str());
                
                // Line from label to node
                draw_list->AddLine(ImVec2(label_pos.x + label_size.x + 5, center.y), ImVec2(center.x - node_radius - 2, center.y), c.color, 1.0f);
            }

            // Commit Info on the right
            float text_x = cursor.x + graph_x_offset + 150.0f; // Fixed offset for alignment
            ImGui::SetCursorScreenPos(ImVec2(text_x, cursor.y + i * row_height + 15));
            
            ImGui::TextColored(ImVec4(0.6f, 0.6f, 0.6f, 1), "%s", c.hash.substr(0, 7).c_str());
            ImGui::SameLine(text_x + 80);
            
            if (ImGui::Selectable(c.subject.c_str(), m_selected_hash == c.hash, ImGuiSelectableFlags_SpanAllColumns, ImVec2(0, 20))) {
                m_selected_hash = c.hash;
            }
            
            ImGui::SameLine(ImGui::GetContentRegionAvail().x - 120);
            ImGui::TextDisabled("%s", c.author.c_str());
        }

        ImGui::EndChild();
    }

private:
    std::vector<GraphCommit> m_commits;
    std::vector<ImU32> m_colors;
    std::string m_selected_hash;

    void LoadCommits() {
        // Advanced git log to get hash, author, relative date, subject, and parents
        // Format: hash | author | date | subject | parent_hashes
        system("git log -n 50 --pretty=format:\"%H|%an|%ar|%s|%P\" > .graph_log.txt 2>&1");
        
        std::ifstream file(".graph_log.txt");
        std::string line;
        m_commits.clear();
        
        std::map<std::string, int> hash_to_idx;
        std::map<int, int> col_allocations; // row -> column
        
        // Temporary store for branch pointers
        system("git branch --format=\"%(objectname)|%(refname:short)\" > .branches.txt 2>&1");
        std::map<std::string, std::string> branch_heads;
        std::ifstream bfile(".branches.txt");
        std::string bline;
        while(std::getline(bfile, bline)) {
            size_t sep = bline.find('|');
            if (sep != std::string::npos) {
                branch_heads[bline.substr(0, sep)] = bline.substr(sep + 1);
            }
        }
        bfile.close();

        int row = 0;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string hash, author, date, subject, parents_p;
            std::getline(ss, hash, '|');
            std::getline(ss, author, '|');
            std::getline(ss, date, '|');
            std::getline(ss, subject, '|');
            std::getline(ss, parents_p, '|');

            GraphCommit c;
            c.hash = hash;
            c.author = author;
            c.date = date;
            c.subject = subject;
            
            if (branch_heads.count(hash)) {
                c.branch_label = branch_heads[hash];
            }

            // Split parents
            std::stringstream pss(parents_p);
            std::string p;
            while(pss >> p) c.parent_hashes.push_back(p);

            m_commits.push_back(c);
            hash_to_idx[hash] = row++;
        }
        file.close();

        // Resolve parent indices and assign columns/colors
        std::map<int, int> active_columns; // column_index -> last_row_used
        
        for (int i = 0; i < (int)m_commits.size(); i++) {
            auto& c = m_commits[i];
            
            // Assign a column if not already set (greedy simple layout)
            bool column_found = false;
            for (int col = 0; col < 10; col++) {
                if (active_columns.find(col) == active_columns.end() || active_columns[col] < i) {
                    c.column = col;
                    active_columns[col] = i; // Will be updated by children
                    column_found = true;
                    break;
                }
            }
            
            c.color = m_colors[c.column % m_colors.size()];

            for (auto& ph : c.parent_hashes) {
                if (hash_to_idx.count(ph)) {
                    int p_idx = hash_to_idx[ph];
                    c.parent_indices.push_back(p_idx);
                    // Reserve this column for the line down to the parent
                    active_columns[c.column] = (std::max)(active_columns[c.column], p_idx);
                }
            }
        }

        system("del .graph_log.txt .branches.txt >nul 2>&1");
    }
};
