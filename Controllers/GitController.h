#pragma once
#include "../Core/AppState.h"
#include "../Utilities/Command_Hub.h"
#include <thread>
#include <fstream>
#include <algorithm>

class GitController {
public:
    static void FetchBranches(std::vector<std::string>& out_branches, std::atomic<bool>& is_fetching) {
        if (is_fetching) return;
        is_fetching = true;
        
        std::thread([&]() {
            Git::Get_Git_All_Branches();
            std::vector<std::string> temp_branches;
            std::ifstream branch_file("All_Branches.txt");
            std::string b_line;
            while(std::getline(branch_file, b_line)) {
                if(!b_line.empty()) {
                    size_t first = b_line.find_first_not_of(" *");
                    if (first != std::string::npos) b_line.erase(0, first);
                    if (b_line.find("remotes/origin/") == 0) b_line.erase(0, 15);
                    if (b_line.find("HEAD ->") != std::string::npos) continue;
                    if (!b_line.empty()) temp_branches.push_back(b_line);
                }
            }
            branch_file.close();
            CMD::Remove_File("All_Branches.txt");

            std::sort(temp_branches.begin(), temp_branches.end());
            temp_branches.erase(std::unique(temp_branches.begin(), temp_branches.end()), temp_branches.end());

            if(temp_branches.empty()) temp_branches.push_back("main");
            out_branches = temp_branches;
            is_fetching = false;
        }).detach();
    }

    static void CreateBranch(const std::string& name) {
        if (name.empty()) return;
        
        std::thread([name]() {
            std::string cmd = "git checkout -b " + name + " || (git commit --allow-empty -m \"Initial commit\" && git checkout -b " + name + ")";
            CMD::Execute_CLI_Command(cmd);
            g_state.settings.push_branch = name;
            g_state.force_branch_refresh = true;
            g_state.SetToast("Branch '" + name + "' created and selected.");
        }).detach();
    }

    static void CheckoutBranch(const std::string& name) {
        std::thread([name]() {
            std::string cmd = "git checkout " + name;
            CMD::Execute_CLI_Command(cmd);
            
            Git::Get_Git_Branch();
            std::ifstream b_file("Branch.txt");
            std::string current;
            if (std::getline(b_file, current)) {
                g_state.current_branch = current;
            }
            b_file.close();
            CMD::Remove_File("Branch.txt");
            g_state.SetToast("Switched to branch: " + name);
        }).detach();
    }
};
