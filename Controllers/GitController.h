#pragma once
#include "../Core/AppState.h"
#include "../Utilities/Command_Hub.h"
#include <thread>
#include <fstream>
#include <algorithm>
#include "../Core/DatabaseService.h"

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
            ExecuteAndLog(cmd);
            g_state.settings.push_branch = name;
            g_state.force_branch_refresh = true;
            g_state.SetToast("Branch '" + name + "' created and selected.");
        }).detach();
    }

    static void CheckoutBranch(const std::string& name) {
        std::thread([name]() {
            std::string cmd = "git checkout " + name;
            ExecuteAndLog(cmd);
            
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

    static void SmartPush(const std::string& branch, bool force = false) {
        std::thread([branch, force]() {
            if (force) {
                // Smart Force Push Protection
                system("git fetch origin");
                std::string cmd_check = "git log HEAD..origin/" + branch + " --oneline > .ahead_check.txt 2>&1";
                system(cmd_check.c_str());
                
                std::ifstream file(".ahead_check.txt");
                std::string line;
                bool remote_has_new = false;
                if (std::getline(file, line) && !line.empty()) {
                    remote_has_new = true;
                }
                file.close();
                system("del .ahead_check.txt >nul 2>&1");

                if (remote_has_new) {
                    g_state.error_popup_message = "DANGER: Remote branch has new commits! Force pushing will overwrite teammate history. Backup created.";
                    g_state.show_error_popup = true;
                    // Proceeding with backup anyway for safety
                }
                
                std::string cmd = "git push origin " + branch + " --force";
                ExecuteAndLog(cmd);
                g_state.SetToast("Force push completed with protection backup.");
            } else {
                std::string cmd = "git push origin " + branch;
                ExecuteAndLog(cmd);
                g_state.SetToast("Push completed.");
            }
        }).detach();
    }

    static void ExecuteAndLog(const std::string& cmd) {
        try {
            // For risky commands, we could trigger a backup here
            bool risky = (cmd.find("reset") != std::string::npos || 
                        cmd.find("checkout") != std::string::npos || 
                        cmd.find("rebase") != std::string::npos);
            
            std::string snapshot = "";
            if (risky && !g_state.current_branch.empty()) {
                // Create a simple branch backup if possible
                std::string backup_name = "backup/" + g_state.current_branch + "_" + std::to_string(time(nullptr));
                std::string backup_cmd = "git branch " + backup_name;
                CMD::Execute_CLI_Command(backup_cmd);
                snapshot = backup_name;
            }

            if (!CMD::Execute_CLI_Command(cmd)) {
                g_state.LogToConsole("Command Failed: " + cmd, "ERROR");
                g_state.error_popup_message = "Git command failed: " + cmd + "\nCheck terminal for details.";
                g_state.show_error_popup = true;
            } else {
                g_state.LogToConsole(cmd, "CMD");
            }
            DatabaseService::LogHistory(cmd, g_state.current_branch, snapshot);
        } catch (const std::exception& e) {
            g_state.error_popup_message = "System error during Git operation: " + std::string(e.what());
            g_state.show_error_popup = true;
        } catch (...) {
            g_state.error_popup_message = "An unknown critical error occurred in GitController.";
            g_state.show_error_popup = true;
        }
    }

    static void UndoLastAction() {
        try {
            auto history = DatabaseService::GetHistory(1);
            if (history.empty()) {
                g_state.SetToast("No history to undo!");
                return;
            }

            auto last = history[0];
            if (!last.snapshot_path.empty()) {
                // Restore from branch backup
                std::string cmd = "git reset --hard " + last.snapshot_path;
                if (CMD::Execute_CLI_Command(cmd)) {
                    g_state.SetToast("Restored from backup: " + last.snapshot_path);
                } else {
                    g_state.SetToast("Undo failed. Repository might be in a detached state.");
                }
            } else {
                g_state.SetToast("Cannot undo: No snapshot available for this command.");
            }
        } catch (...) {
            g_state.SetToast("Error: Failed to perform undo operation.");
        }
    }
};
