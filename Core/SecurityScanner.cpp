#include "SecurityScanner.h"
#include "../AI_Services/GitChangeAnalyzer.h"
#include "../Utilities/Command_Hub.h"
#include <fstream>
#include <sstream>

const std::vector<std::pair<std::string, std::string>> SecurityScanner::s_secret_patterns = {
    {"AWS Key", "AKIA[0-9A-Z]{16}"},
    {"JWT Secret", "eyJ[A-Za-z0-9-_=]+\\.[A-Za-z0-9-_=]+\\.?[A-Za-z0-9-_.+/=]*"},
    {"Generic Secret", "(?i)(api_key|secret|password|passwd|auth_token)\\s*[:=]\\s*['\"]([^'\"]+)['\"]"},
    {"Private Key", "-----BEGIN [A-Z ]+ PRIVATE KEY-----"}
};

std::vector<SecretFinding> SecurityScanner::ScanStagedChanges() {
    std::vector<SecretFinding> findings;
    
    auto staged = GitChangeAnalyzer::GetStagedFiles();
    auto modified = GitChangeAnalyzer::GetModifiedFiles();
    
    std::vector<std::string> all_files = staged;
    for(const auto& f : modified) {
        if (std::find(all_files.begin(), all_files.end(), f) == all_files.end()) {
            all_files.push_back(f);
        }
    }

    for (const auto& file_path : all_files) {
        std::string diff = GitChangeAnalyzer::GetFileDiff(file_path);
        if (diff.empty()) continue;

        std::stringstream ss(diff);
        std::string line;
        int line_num = 0;

        while (std::getline(ss, line)) {
            line_num++;
            if (line.empty() || line[0] != '+') continue; 

            for (const auto& pattern : s_secret_patterns) {
                std::regex re(pattern.second);
                std::smatch match;
                if (std::regex_search(line, match, re)) {
                    findings.push_back({file_path, line_num, pattern.first, line});
                }
            }
        }
    }
    return findings;
}

std::string SecurityScanner::SimulateCommand(const std::string& cmd) {
    if (cmd.find("git clean") != std::string::npos) {
        std::string sim_cmd = cmd + " -n > .sim_output.txt 2>&1";
        system(sim_cmd.c_str());
    } else if (cmd.find("git reset") != std::string::npos) {
        return "Simulation: This will move HEAD to a different commit and potentially discard local changes.";
    } else {
        return "Simulation not available for this command.";
    }

    std::ifstream file(".sim_output.txt");
    std::stringstream buffer;
    buffer << file.rdbuf();
    file.close();
    system("del .sim_output.txt >nul 2>&1");
    
    return buffer.str().empty() ? "No files affected." : buffer.str();
}
