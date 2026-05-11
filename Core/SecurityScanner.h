#pragma once
#include <string>
#include <vector>
#include <regex>
#include "Types.h"

class SecurityScanner {
public:
    static std::vector<SecretFinding> ScanStagedChanges();
    static std::string SimulateCommand(const std::string& cmd);
    
private:
    static const std::vector<std::pair<std::string, std::string>> s_secret_patterns;
};
