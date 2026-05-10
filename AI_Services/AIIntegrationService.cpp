#include "AIIntegrationService.h"
#include "GeminiAI.h"
#include "GitChangeAnalyzer.h"
#include "ApiClient.h"
#include <fstream>
#include <iostream>
#include <ctime>
#include <iomanip>
#include <sstream>

static bool g_ai_initialized = false;

bool AIIntegrationService::Initialize(const std::string& gemini_api_key)
{
    if (gemini_api_key.empty())
    {
        std::cerr << "[AIIntegrationService] Error: API key is empty\n";
        return false;
    }

    g_ai_initialized = GeminiAI::Initialize(gemini_api_key);

    if (g_ai_initialized)
    {
        std::cout << "[AIIntegrationService] Successfully initialized with Gemini API\n";
    }
    else
    {
        std::cerr << "[AIIntegrationService] Failed to initialize Gemini API\n";
    }

    return g_ai_initialized;
}

std::string AIIntegrationService::GenerateCommitMessage(const std::string& branch)
{
    if (!g_ai_initialized)
    {
        return "[ERROR] AI service not initialized. Please configure API key in settings.";
    }

    if (!CheckInternetConnection())
    {
        return "[ERROR] Internet connection not available. Please check your network connection.";
    }

    std::cout << "[AIIntegrationService] Generating commit message...\n";

    auto file_changes = GitChangeAnalyzer::GetFileChangesForAI();

    if (file_changes.empty())
    {
        return "[INFO] No changes detected to generate commit message.";
    }

    return GeminiAI::GenerateCommitMessage(file_changes, branch);
}

std::string AIIntegrationService::GenerateDocumentation(const DocumentationOptions& options)
{
    if (!g_ai_initialized)
    {
        return "[ERROR] AI service not initialized. Please configure API key in settings.";
    }

    if (!CheckInternetConnection())
    {
        return "[ERROR] Internet connection not available. Please check your network connection.";
    }

    std::cout << "[AIIntegrationService] Generating documentation...\n";

    switch (options.type)
    {
        case DocumentationOptions::DocType::FULL_PROGRAM:
            if (options.target_file.empty())
            {
                return "[ERROR] No file specified for documentation.";
            }
            return GeminiAI::GenerateFullDocumentation(options.target_file);

        case DocumentationOptions::DocType::COMMIT_CHANGES:
            if (options.commit_hash.empty())
            {
                return "[ERROR] No commit hash specified.";
            }
            return GeminiAI::GenerateCommitChangesDocumentation(options.commit_hash);

        case DocumentationOptions::DocType::STAGED_CHANGES:
            return GeminiAI::GenerateStagedChangesDocumentation();

        case DocumentationOptions::DocType::CURRENT_CHANGES:
            // Similar to staged but includes all changes
            {
                auto changes = GitChangeAnalyzer::GetFileChangesForAI();
                if (changes.empty())
                {
                    return "[INFO] No changes detected.";
                }

                std::string prompt = "Create technical documentation for the following repository changes:\n";
                for (const auto& change : changes)
                {
                    prompt += "- " + change + "\n";
                }
                prompt += "\nInclude: summary, affected modules, breaking changes, migration notes.";

                return GeminiAI::SendRequest(prompt);
            }

        default:
            return "[ERROR] Unknown documentation type.";
    }
}

bool AIIntegrationService::IsInitialized()
{
    return g_ai_initialized && !GeminiAI::s_api_key.empty();
}

bool AIIntegrationService::CheckInternetConnection()
{
    return ApiClient::IsInternetAvailable();
}

bool AIIntegrationService::SaveToFile(const std::string& content, const std::string& filename)
{
    std::ofstream file(filename, std::ios::app);

    if (!file.is_open())
    {
        std::cerr << "[AIIntegrationService] Error: Cannot open file " << filename << " for writing\n";
        return false;
    }

    // Add timestamp
    auto now = std::time(nullptr);
    auto tm = *std::localtime(&now);
    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");

    file << "\n======================================\n";
    file << "Generated: " << oss.str() << "\n";
    file << "======================================\n";
    file << content << "\n";

    file.close();

    std::cout << "[AIIntegrationService] Documentation saved to " << filename << "\n";
    return true;
}
