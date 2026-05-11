#include "GeminiAI.h"
#include "ApiClient.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <vector>

std::string GeminiAI::s_api_key = "";

// ============================================================================
// Minimal JSON helpers — no external library needed
// ============================================================================

// Escape a raw string so it is safe to embed inside a JSON string value.
static std::string JsonEscape(const std::string& s)
{
    std::string out;
    out.reserve(s.size() + 32);
    for (unsigned char c : s)
    {
        switch (c)
        {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (c < 0x20) { char buf[8]; snprintf(buf,8,"\\u%04x",c); out+=buf; }
                else out += (char)c;
        }
    }
    return out;
}

// Extract the first JSON string value for a given key.
// Handles escape sequences inside the value.
static std::string JsonExtract(const std::string& json, const std::string& key)
{
    std::string needle = "\"" + key + "\"";
    size_t pos = json.find(needle);
    if (pos == std::string::npos) return "";

    pos = json.find(':', pos + needle.size());
    if (pos == std::string::npos) return "";
    pos++;

    // skip whitespace
    while (pos < json.size() && (json[pos]==' '||json[pos]=='\t'||json[pos]=='\n'||json[pos]=='\r')) pos++;
    if (pos >= json.size() || json[pos] != '"') return "";
    pos++; // skip opening quote

    std::string result;
    while (pos < json.size())
    {
        char c = json[pos++];
        if (c == '\\' && pos < json.size())
        {
            char e = json[pos++];
            switch (e)
            {
                case '"':  result += '"';  break;
                case '\\': result += '\\'; break;
                case 'n':  result += '\n'; break;
                case 'r':  result += '\r'; break;
                case 't':  result += '\t'; break;
                case 'u':  pos += 4;       break; // skip unicode escapes
                default:   result += e;    break;
            }
        }
        else if (c == '"') break; // closing quote
        else result += c;
    }
    return result;
}

// Build a simple Gemini request body from a prompt string.
static std::string BuildRequestBody(const std::string& prompt)
{
    return "{\"contents\":[{\"parts\":[{\"text\":\"" + JsonEscape(prompt) + "\"}]}]}";
}

// Parse the Gemini REST response and return the generated text (or an error string).
static std::string ParseGeminiResponse(const std::string& response)
{
    if (response.empty())
        return "[ERROR] Empty response from API.";

    // Check for API-level error first
    if (response.find("\"error\"") != std::string::npos)
    {
        std::string msg = JsonExtract(response, "message");
        return "[ERROR] Gemini API: " + (msg.empty() ? "Unknown error" : msg);
    }

    // Extract the generated text (first "text" field inside candidates)
    std::string text = JsonExtract(response, "text");
    if (text.empty())
        return "[ERROR] Unexpected response format from Gemini API.";

    return text;
}

// ============================================================================
// GeminiAI public methods
// ============================================================================

bool GeminiAI::Initialize(const std::string& api_key)
{
    s_api_key = api_key;
    return ApiClient::Initialize(api_key);
}

std::string GeminiAI::SendRequest(const std::string& prompt)
{
    if (s_api_key.empty())
        return "[ERROR] API key not initialized. Please configure Gemini API key in settings.";

    if (!ApiClient::IsInternetAvailable())
        return "[ERROR] Internet connection not available. Please check your connection.";

    // Fallback chain for May 2026 free tier
    std::vector<std::string> models = {
        "gemini-2.5-flash", // Highest quality (500 RPD)
        "gemini-2.0-flash", // Fast/High Volume (1500 RPD)
        "gemini-1.5-flash"  // Most stable (1500 RPD)
    };

    std::string last_error = "";
    std::string body = BuildRequestBody(prompt);

    for (const auto& model : models)
    {
        std::string url = "https://generativelanguage.googleapis.com/v1beta/models/" + model + ":generateContent?key=" + s_api_key;
        std::string response;
        
        std::cout << "[GeminiAI] Requesting via " << model << "...\n";
        int status = ApiClient::MakeRequest(url, body, response);

        if (status == 200)
        {
            std::string result = ParseGeminiResponse(response);
            if (result.find("[ERROR]") == std::string::npos) return result;
            
            last_error = result;
            std::cout << "[GeminiAI] " << model << " returned parse error. Trying next...\n";
            continue;
        }
        else if (status == 429)
        {
            last_error = "[ERROR] Quota exceeded for " + model + ". Falling back...";
            std::cout << "[GeminiAI] Quota exceeded for " << model << ".\n";
            continue;
        }
        else if (status == 404)
        {
            last_error = "[ERROR] Model " + model + " not found. Falling back...";
            std::cout << "[GeminiAI] " << model << " not found (404).\n";
            continue;
        }
        else
        {
            last_error = "[ERROR] Model " + model + " failed with status " + std::to_string(status);
            std::cout << "[GeminiAI] " << model << " failed (Status " << status << ").\n";
            continue;
        }
    }

    return last_error.empty() ? "[ERROR] All AI models failed." : last_error;
}

std::string GeminiAI::Generate(PromptType type, const std::string& context, const std::string& additional_info)
{
    std::string prompt;
    switch (type)
    {
    case PromptType::COMMIT_MESSAGE:
        prompt = "Analyze the following changes and generate a high-quality git commit message.\n"
                 "Format: Use Conventional Commits (e.g., feat(auth): add login validation).\n"
                 "Include a summary line, then a blank line, then a detailed description if relevant.\n"
                 "Rules: Imperative mood, no period at end of summary.\n\n"
                 "Changes:\n" + context + "\n" + (additional_info.empty() ? "" : "Additional Info: " + additional_info + "\n") +
                 "Generate ONLY the message.";
        break;

    case PromptType::PULL_REQUEST:
        prompt = "Generate a comprehensive Pull Request description based on the following diff.\n"
                 "Sections to include:\n"
                 "## Summary\n(Brief overview of the change)\n"
                 "## Changes\n(Bullet points of specific modifications)\n"
                 "## Breaking Changes\n(List any if found, else 'None')\n"
                 "## Testing Instructions\n(How to verify these changes)\n"
                 "## Screenshots Checklist\n(Reminder to add screenshots)\n\n"
                 "Diff:\n" + context + "\n" + (additional_info.empty() ? "" : "Context: " + additional_info + "\n") +
                 "Generate professional markdown output.";
        break;

    case PromptType::CODE_REVIEW:
        prompt = "Perform a professional code review of the following diff.\n"
                 "Focus on:\n"
                 "1. Potential bugs or logical errors\n"
                 "2. Security risks (secrets, SQL injection, etc.)\n"
                 "3. Performance optimizations\n"
                 "4. Readability and style\n"
                 "5. TODOs or debug logs (console.log, etc.)\n\n"
                 "Diff:\n" + context + "\n" +
                 "Format: Markdown list of findings with severity (INFO/WARNING/CRITICAL).";
        break;

    case PromptType::MERGE_CONFLICT:
        prompt = "Analyze the following git merge conflict and suggest a resolution.\n"
                 "Context:\n" + context + "\n" +
                 "Rules:\n"
                 "1. Explain why the conflict occurred\n"
                 "2. Suggest the safest way to merge the changes\n"
                 "3. Provide the final resolved code block if possible\n\n"
                 "Generate a helpful guide for the developer.";
        break;

    case PromptType::REPO_EXPLAINER:
        prompt = "Analyze the following repository structure and explain its architecture.\n"
                 "Structure:\n" + context + "\n" +
                 "Include:\n"
                 "1. Core modules and their purposes\n"
                 "2. Entry points\n"
                 "3. Data flow overview\n"
                 "4. Tech stack (inferred)\n"
                 "5. Recommendations for new developers\n\n"
                 "Generate professional documentation.";
        break;

    default:
        return "[ERROR] Unsupported prompt type.";
    }

    return SendRequest(prompt);
}

std::string GeminiAI::GenerateCommitMessage(const std::vector<std::string>& file_changes,
                                             const std::string& branch)
{
    if (file_changes.empty())
        return "[ERROR] No file changes provided for commit message generation.";

    std::string changes_text;
    for (size_t i = 0; i < file_changes.size(); ++i)
        changes_text += std::to_string(i + 1) + ". " + file_changes[i] + "\n";

    std::string prompt =
        "Analyze the following file changes and generate a concise, professional git commit message.\n"
        "Rules:\n"
        "1. Keep subject line to 50 characters or less\n"
        "2. Use imperative mood (\"Add\" not \"Added\")\n"
        "3. Do not end with a period\n"
        "4. Provide a brief description after a blank line if needed\n\n"
        "File Changes:\n" + changes_text + "\n"
        "Generate ONLY the commit message, no markdown formatting.\n";

    if (!branch.empty())
        prompt += "Branch: " + branch + "\n";

    return SendRequest(prompt);
}

std::string GeminiAI::GeneratePullRequest(const std::string& diff)
{
    return Generate(PromptType::PULL_REQUEST, diff);
}

std::string GeminiAI::GenerateCodeReview(const std::string& diff)
{
    return Generate(PromptType::CODE_REVIEW, diff);
}

std::string GeminiAI::GenerateFullDocumentation(const std::string& file_path)
{
    std::ifstream file(file_path);
    if (!file.is_open())
        return "[ERROR] Cannot open file: " + file_path;

    std::stringstream buf;
    buf << file.rdbuf();
    std::string content = buf.str();
    file.close();

    if (content.size() > 20000)
        content = content.substr(0, 20000) + "\n... [truncated for API limits]";

    std::string prompt =
        "Generate comprehensive documentation for the following code file.\n"
        "Include: 1) Overview/Purpose 2) Key classes and functions 3) Dependencies "
        "4) Usage examples 5) Implementation notes\n\nCode:\n```\n" + content + "\n```\n"
        "Generate professional documentation suitable for a README.";

    return SendRequest(prompt);
}

std::string GeminiAI::GenerateCommitChangesDocumentation(const std::string& commit_hash)
{
    std::string cmd = "git show --stat " + commit_hash + " > .commit_diff.txt 2>&1";
    system(cmd.c_str());

    std::ifstream file(".commit_diff.txt");
    if (!file.is_open())
        return "[ERROR] Failed to retrieve commit information.";

    std::stringstream buf;
    buf << file.rdbuf();
    std::string diff = buf.str();
    file.close();
    system("del .commit_diff.txt >nul 2>&1");

    if (diff.size() > 15000) diff = diff.substr(0, 15000) + "\n... [truncated]";

    std::string prompt =
        "Create a summary document for the changes in this git commit.\n"
        "Include: 1) What was changed 2) Why (inferred) 3) Impact on modules "
        "4) Potential issues\n\nCommit Diff:\n" + diff + "\nCreate a professional technical summary.";

    return SendRequest(prompt);
}

std::string GeminiAI::GenerateStagedChangesDocumentation()
{
    system("git diff --cached > .staged_changes.txt 2>&1");

    std::ifstream file(".staged_changes.txt");
    if (!file.is_open())
        return "[ERROR] Failed to retrieve staged changes.";

    std::stringstream buf;
    buf << file.rdbuf();
    std::string staged = buf.str();
    file.close();
    system("del .staged_changes.txt >nul 2>&1");

    if (staged.empty())
        return "[INFO] No staged changes found.";
    if (staged.size() > 15000)
        staged = staged.substr(0, 15000) + "\n... [truncated]";

    std::string prompt =
        "Create technical documentation for the following staged git changes.\n"
        "Include: 1) Summary 2) Affected components 3) Breaking changes "
        "4) Migration notes 5) Testing recommendations\n\nStaged Changes:\n" + staged +
        "\nCreate a professional technical summary for developers.";

    return SendRequest(prompt);
}
