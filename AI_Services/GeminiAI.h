#pragma once
#include <string>
#include <vector>

class GeminiAI
{
public:
    static bool Initialize(const std::string& api_key);
    static std::string GenerateCommitMessage(const std::vector<std::string>& file_changes, const std::string& branch = "");
    static std::string GenerateFullDocumentation(const std::string& file_path);
    static std::string GenerateCommitChangesDocumentation(const std::string& commit_hash);
    static std::string GenerateStagedChangesDocumentation();
    static std::string SendRequest(const std::string& prompt);

    static std::string s_api_key;   // kept public so AIIntegrationService can check it

};
