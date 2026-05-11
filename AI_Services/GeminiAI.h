#pragma once
#include <string>
#include <vector>

class GeminiAI
{
public:
    enum class PromptType {
        COMMIT_MESSAGE,
        PULL_REQUEST,
        CODE_REVIEW,
        MERGE_CONFLICT,
        REPO_EXPLAINER
    };

    static bool Initialize(const std::string& api_key);
    
    // Core Generation Method
    static std::string Generate(PromptType type, const std::string& context, const std::string& additional_info = "");

    // Specialized helpers (Legacy & New)
    static std::string GenerateCommitMessage(const std::vector<std::string>& file_changes, const std::string& branch = "");
    static std::string GeneratePullRequest(const std::string& diff);
    static std::string GenerateCodeReview(const std::string& diff);
    static std::string GenerateFullDocumentation(const std::string& file_path);
    static std::string GenerateCommitChangesDocumentation(const std::string& commit_hash);
    static std::string GenerateStagedChangesDocumentation();
    
    static std::string SendRequest(const std::string& prompt);

    static std::string s_api_key;
};
