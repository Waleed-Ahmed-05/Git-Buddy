# AI Integration Service - Implementation Guide

## Overview

This module adds AI-powered functionality to Git Buddy, including:
1. **Auto-Generated Commit Messages** - Analyzes file changes and generates professional commit messages
2. **Full Program Documentation** - Creates comprehensive documentation from source code
3. **Changes Documentation** - Documents changes in commits or staged changes
4. **Free API Integration** - Uses Google Gemini API (unlimited free tier)

## Architecture

### Modules

#### 1. `ApiClient` (ApiClient.h/cpp)
- **Purpose**: Low-level HTTP client for API communication
- **Key Methods**:
  - `Initialize(api_key)` - Setup API key
  - `MakeRequest(url, payload, response)` - Generic HTTP POST request
  - `IsInternetAvailable()` - Check internet connectivity

#### 2. `GeminiAI` (GeminiAI.h/cpp)
- **Purpose**: Gemini API-specific wrapper
- **Key Methods**:
  - `Initialize(api_key)` - Setup with Gemini API key
  - `GenerateCommitMessage(changes, branch)` - AI commit message generation
  - `GenerateFullDocumentation(file_path)` - Document entire file
  - `GenerateCommitChangesDocumentation(commit_hash)` - Document specific commit
  - `GenerateStagedChangesDocumentation()` - Document staged changes
  - `SendRequest(prompt)` - Generic AI request

#### 3. `GitChangeAnalyzer` (GitChangeAnalyzer.h/cpp)
- **Purpose**: Extract git change information
- **Key Methods**:
  - `GetModifiedFiles()` - List of modified files
  - `GetStagedFiles()` - List of staged files
  - `GetFileChangesForAI()` - Formatted changes for AI processing
  - `GetCommitHistory(count)` - Recent commit list
  - `GetCommitDiff(commit_hash)` - Specific commit diff

#### 4. `AISettings` (AISettings.h/cpp)
- **Purpose**: Configuration management
- **Key Methods**:
  - `Initialize()` - Load settings from config file
  - `GetGeminiApiKey()` - Retrieve API key
  - `SetGeminiApiKey(key)` - Store API key
  - `IsAIEnabled()` - Check if AI is enabled

#### 5. `AIIntegrationService` (AIIntegrationService.h/cpp)
- **Purpose**: Main service class (HIGH-LEVEL API)
- **Key Methods**:
  - `Initialize(api_key)` - Setup service
  - `GenerateCommitMessage(branch)` - Generate commit message
  - `GenerateDocumentation(options)` - Generate documentation
  - `IsInitialized()` - Check initialization status
  - `CheckInternetConnection()` - Verify connectivity
  - `SaveToFile(content, filename)` - Save generated content

## Setup Instructions

### Step 1: Get Free Gemini API Key

1. Visit: https://ai.google.dev/
2. Click "Get API Key"
3. Create or select a Google Cloud project
4. Copy your API key (starts with `AIza...`)

### Step 2: Update CMakeLists.txt

Add the following dependencies to your CMakeLists.txt:

```cmake
# Add these packages
find_package(CURL REQUIRED)
find_package(nlohmann_json 3.2.0 REQUIRED)

# Add AI Services sources to your executable
set(AI_SERVICES_SOURCES
    AI_Services/ApiClient.cpp
    AI_Services/GeminiAI.cpp
    AI_Services/GitChangeAnalyzer.cpp
    AI_Services/AISettings.cpp
    AI_Services/AIIntegrationService.cpp
)

# Include in your main target
add_executable(GitBuddy ${PROJECT_SOURCES} ${IMGUI_SOURCES} ${AI_SERVICES_SOURCES})

# Link libraries
target_link_libraries(GitBuddy PRIVATE 
    d3d11 d3dcompiler dwmapi
    CURL::libcurl
    nlohmann_json::nlohmann_json
)

# Include directories
target_include_directories(GitBuddy PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${IMGUI_DIR}"
    "${IMGUI_DIR}/backends"
    "${CMAKE_CURRENT_SOURCE_DIR}/AI_Services"
)
```

### Step 3: Install Dependencies (vcpkg recommended)

```bash
vcpkg install curl:x64-windows
vcpkg install nlohmann-json:x64-windows
vcpkg integrate install
```

Or manually:
- **libcurl**: Download from https://curl.se/download.html
- **nlohmann/json**: Header-only library - copy `json.hpp` to your includes

### Step 4: Include in GuiMain.cpp

Add these includes at the top:

```cpp
#include "AI_Services/AIIntegrationService.h"
#include "AI_Services/AISettings.h"
#include "AI_Services/DocumentationOptions.h"
```

### Step 5: Initialize in AppState

Update your `AppState` struct:

```cpp
struct AppState {
    // ... existing code ...

    // AI Settings
    char ai_api_key[512] = "";
    bool ai_enabled = false;
    std::string ai_status_message = "";
};
```

## Usage in GUI

### Example 1: Generate Commit Message (Settings Tab)

Add this button in the Settings or Changes panel:

```cpp
ImGui::Separator();
ImGui::SetWindowFontScale(1.4f);
ImGui::Text("AI-Powered Commit Message Generator");
ImGui::SetWindowFontScale(1.0f);

if (ImGui::InputTextWithHint("##aikey", "Gemini API Key", 
    g_state.ai_api_key, sizeof(g_state.ai_api_key), 
    ImGuiInputTextFlags_Password)) 
{
    // API key updated
}

if (ImGui::Button("Save API Key", ImVec2(150, 0)))
{
    AISettings::Initialize();
    AISettings::SetGeminiApiKey(g_state.ai_api_key);
    AIIntegrationService::Initialize(g_state.ai_api_key);
    g_state.ai_status_message = "API key saved successfully!";
}

ImGui::Separator();

if (ImGui::Button("Generate Commit Message (AI)", ImVec2(250, 0)))
{
    if (!AIIntegrationService::IsInitialized())
    {
        g_state.ai_status_message = "Please configure API key first!";
    }
    else
    {
        // Run in separate thread
        std::thread([&]() {
            std::string commit_msg = AIIntegrationService::GenerateCommitMessage(g_state.current_branch);
            strcpy_s(g_state.commit_message_buf, sizeof(g_state.commit_message_buf), commit_msg.c_str());
        }).detach();
    }
}

if (!g_state.ai_status_message.empty())
{
    ImGui::TextColored(ImVec4(0, 1, 0, 1), "%s", g_state.ai_status_message.c_str());
}
```

### Example 2: Generate Documentation

```cpp
ImGui::Separator();
ImGui::SetWindowFontScale(1.4f);
ImGui::Text("AI-Powered Documentation Generator");
ImGui::SetWindowFontScale(1.0f);

static int doc_type = 0;
ImGui::RadioButton("Full Program", &doc_type, 0);
ImGui::RadioButton("Commit Changes", &doc_type, 1);
ImGui::RadioButton("Staged Changes", &doc_type, 2);

if (doc_type == 0) // Full Program
{
    static char target_file[256] = "";
    ImGui::InputText("Target File", target_file, 256);

    if (ImGui::Button("Generate Full Documentation"))
    {
        std::thread([target_file]() {
            DocumentationOptions opts;
            opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
            opts.target_file = target_file;
            std::string doc = AIIntegrationService::GenerateDocumentation(opts);
            AIIntegrationService::SaveToFile(doc, "AI_Generated_Documentation.md");
        }).detach();
    }
}
else if (doc_type == 1) // Commit Changes
{
    static char commit_hash[256] = "";
    ImGui::InputText("Commit Hash", commit_hash, 256);

    if (ImGui::Button("Generate Commit Documentation"))
    {
        std::thread([commit_hash]() {
            DocumentationOptions opts;
            opts.type = DocumentationOptions::DocType::COMMIT_CHANGES;
            opts.commit_hash = commit_hash;
            std::string doc = AIIntegrationService::GenerateDocumentation(opts);
            AIIntegrationService::SaveToFile(doc, "AI_Commit_Documentation.md");
        }).detach();
    }
}
else if (doc_type == 2) // Staged Changes
{
    if (ImGui::Button("Generate Staged Changes Documentation"))
    {
        std::thread([]() {
            DocumentationOptions opts;
            opts.type = DocumentationOptions::DocType::STAGED_CHANGES;
            std::string doc = AIIntegrationService::GenerateDocumentation(opts);
            AIIntegrationService::SaveToFile(doc, "AI_Staged_Changes_Documentation.md");
        }).detach();
    }
}
```

### Example 3: Main Thread Integration

In `main()` function:

```cpp
// After Settings::Create_Settings_File
AISettings::Initialize();
std::string saved_api_key = AISettings::GetGeminiApiKey();
if (!saved_api_key.empty())
{
    AIIntegrationService::Initialize(saved_api_key);
    strcpy_s(g_state.ai_api_key, saved_api_key.c_str());
}
```

## API Rate Limits

Google Gemini Free Tier:
- **Requests per minute**: 60 for text generation
- **Tokens per minute**: 4,000,000 TPM (text generation)
- **No daily limit** for free tier

This is more than sufficient for commit messages and documentation generation.

## Error Handling

All functions return error messages prefixed with `[ERROR]` or `[INFO]`:

```cpp
std::string result = AIIntegrationService::GenerateCommitMessage();
if (result.find("[ERROR]") != std::string::npos)
{
    // Handle error
    std::cerr << result << "\n";
}
else
{
    // Use result
}
```

## File Structure

```
Project Root/
├── AI_Services/
│   ├── ApiClient.h
│   ├── ApiClient.cpp
│   ├── GeminiAI.h
│   ├── GeminiAI.cpp
│   ├── GitChangeAnalyzer.h
│   ├── GitChangeAnalyzer.cpp
│   ├── AISettings.h
│   ├── AISettings.cpp
│   ├── AIIntegrationService.h
│   ├── AIIntegrationService.cpp
│   └── AI_INTEGRATION_GUIDE.md (this file)
├── GuiMain.cpp (modified)
├── CMakeLists.txt (modified)
└── ... other existing files ...
```

## Configuration File

An `ai_settings.config` file is automatically created:

```
# AI Integration Settings
# Gemini API Key: Get from https://ai.google.dev/
gemini_api_key=

# Enable AI Features (true/false)
ai_enabled=true
```

## Troubleshooting

### "Internet connection not available"
- Check your network connection
- Verify firewall allows HTTPS connections
- Test with: `curl -I https://www.google.com`

### "API key not initialized"
- Go to Settings tab
- Enter your Gemini API key
- Click "Save API Key"
- Verify at: https://ai.google.dev/

### "Unexpected response format"
- Verify API key is valid
- Check Gemini API documentation
- May indicate API rate limiting - wait a moment before retrying

### "Cannot open file for writing"
- Check directory permissions
- Ensure disk space is available
- Try running as administrator

## Best Practices

1. **API Key Security**
   - Never commit API keys to version control
   - Add `ai_settings.config` to `.gitignore`
   - Use environment variables for sensitive data in production

2. **Error Handling**
   - Always check initialization before using AI features
   - Implement retry logic for network failures
   - Cache generated documentation when possible

3. **Performance**
   - Run AI requests in separate threads to avoid freezing UI
   - Implement cancellation tokens for long-running operations
   - Show progress indicators during generation

4. **Documentation Generation**
   - Limit file sizes (>20KB may be truncated)
   - For large codebases, generate documentation per module
   - Use specific commit hashes for precise change tracking

## Future Enhancements

- Support for other AI providers (Claude, OpenAI with free tier)
- Batch documentation generation
- Custom prompt templates
- Documentation caching and version control
- AI-powered code review suggestions
- Integration with PR/MR workflows

## Support

For issues or questions:
1. Check the troubleshooting section above
2. Review Gemini API documentation: https://ai.google.dev/
3. Verify your API key at: https://ai.google.dev/

---

**Version**: 1.0  
**Last Updated**: 2024  
**Compatibility**: C++17, Windows (DirectX 11)
