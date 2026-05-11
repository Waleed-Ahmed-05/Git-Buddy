#pragma once
#include <string>
#include <vector>
#include <map>
#include "Types.h"

class AnalyticsService {
public:
    static BranchHealth AnalyzeBranch(const std::string& branch, const std::string& main_branch = "main");
    static std::vector<FileHotspot> GetRepositoryHotspots();
    static std::string DetectDependencyConflicts();
};
