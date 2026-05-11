#pragma once
#include <string>
#include <vector>

struct SecretFinding {
    std::string file;
    int line;
    std::string type;
    std::string snippet;
};

struct FileHotspot {
    std::string path;
    int commit_count;
    float risk_score;
};

struct BranchHealth {
    std::string name;
    int ahead;
    int behind;
    float conflict_probability;
};
