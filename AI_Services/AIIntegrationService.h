#pragma once

#include <string>
#include <vector>
#include <memory>

// Structure to hold documentation generation options
struct DocumentationOptions
{
    enum class DocType
    {
        FULL_PROGRAM,           // Document entire program
        COMMIT_CHANGES,         // Document specific commit changes
        STAGED_CHANGES,         // Document current staged changes
        CURRENT_CHANGES         // Document all current uncommitted changes
    };

    DocType type = DocType::FULL_PROGRAM;
    std::string target_file;  // For FULL_PROGRAM
    std::string commit_hash;  // For COMMIT_CHANGES
};

class AIIntegrationService
{
public:
    // Initialize AI service with API key
    static bool Initialize(const std::string& gemini_api_key);

    // Generate commit message from current changes
    static std::string GenerateCommitMessage(const std::string& branch = "");

    // Generate documentation using various options
    static std::string GenerateDocumentation(const DocumentationOptions& options);

    // Generate pull request description from staged changes or specific branch
    static std::string GeneratePullRequest(const std::string& diff = "");

    // Perform code review on staged changes
    static std::string PerformCodeReview(const std::string& diff = "");

    // Explain repository architecture
    static std::string ExplainRepository();

    // Suggest resolutions for merge conflicts
    static std::string ResolveConflicts();

    // Get status of initialization
    static bool IsInitialized();

    // Check if internet is available
    static bool CheckInternetConnection();

    // Save generated content to file
    static bool SaveToFile(const std::string& content, const std::string& filename);
};
