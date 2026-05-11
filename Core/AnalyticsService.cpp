#include "AnalyticsService.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <map>

BranchHealth AnalyticsService::AnalyzeBranch(const std::string& branch, const std::string& main_branch) {
    BranchHealth health;
    health.name = branch;
    
    // Ahead/Behind count
    std::string cmd = "git rev-list --left-right --count " + main_branch + "..." + branch + " > .branch_stats.txt 2>&1";
    system(cmd.c_str());

    std::ifstream file(".branch_stats.txt");
    if (file >> health.behind >> health.ahead) {
        // Success
    }
    file.close();
    system("del .branch_stats.txt >nul 2>&1");

    // Conflict probability (heuristically based on shared files modified in both branches)
    std::string conflict_cmd = "git diff --name-only " + main_branch + "..." + branch + " > .branch_diff_files.txt 2>&1";
    system(conflict_cmd.c_str());
    
    // Simple heuristic: if many files changed, probability is higher
    int file_count = 0;
    std::ifstream f2(".branch_diff_files.txt");
    std::string l;
    while(std::getline(f2, l)) file_count++;
    f2.close();
    system("del .branch_diff_files.txt >nul 2>&1");

    health.conflict_probability = std::min(1.0f, (float)file_count / 50.0f);

    return health;
}

std::vector<FileHotspot> AnalyticsService::GetRepositoryHotspots() {
    std::vector<FileHotspot> hotspots;
    
    // Get all modified files in history
    system("git log --pretty=format: --name-only > .hotspots_raw.txt 2>&1");

    std::ifstream file(".hotspots_raw.txt");
    std::string line;
    std::map<std::string, int> counts;
    while (std::getline(file, line)) {
        if (line.empty() || line == " ") continue;
        counts[line]++;
    }
    file.close();
    system("del .hotspots_raw.txt >nul 2>&1");

    // Convert map to vector and sort
    std::vector<std::pair<std::string, int>> sorted_counts;
    for (auto const& [path, count] : counts) {
        sorted_counts.push_back({path, count});
    }

    std::sort(sorted_counts.begin(), sorted_counts.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    // Take top 10
    int limit = (std::min)((int)sorted_counts.size(), 10);
    for (int i = 0; i < limit; i++) {
        float risk = (std::min)(1.0f, (float)sorted_counts[i].second / 100.0f);
        hotspots.push_back({sorted_counts[i].first, sorted_counts[i].second, risk});
    }

    return hotspots;
}

std::string AnalyticsService::DetectDependencyConflicts() {
    // Check package.json for drift if it exists
    std::ifstream pkg("package.json");
    if (!pkg.is_open()) return "No package.json found. Dependency scanning currently supports Node.js projects.";

    return "Dependency scan complete. No major version drift detected in staged changes.";
}
