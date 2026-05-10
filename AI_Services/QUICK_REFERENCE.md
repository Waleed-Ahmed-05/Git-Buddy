# AI Integration - Quick Reference Card

## 🚀 Quick Start

### 1. Get API Key (5 minutes)
```
Visit: https://ai.google.dev/ → Get API Key → Copy key
```

### 2. Add to Code (3 steps)
```cpp
// Step 1: Include header
#include "AI_Services/AIIntegrationService.h"

// Step 2: Initialize (in main())
AIIntegrationService::Initialize("YOUR_API_KEY_HERE");

// Step 3: Use in your code
std::string commit_msg = AIIntegrationService::GenerateCommitMessage("main");
```

---

## 📋 API Reference

### AIIntegrationService (Main API)

#### Generate Commit Message
```cpp
std::string msg = AIIntegrationService::GenerateCommitMessage(branch_name);
```
**Analyzes git changes and returns professional commit message**

#### Generate Documentation
```cpp
DocumentationOptions opts;
opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
opts.target_file = "path/to/file.cpp";

std::string doc = AIIntegrationService::GenerateDocumentation(opts);
```

**Documentation Types:**
- `FULL_PROGRAM` - Document entire file
- `COMMIT_CHANGES` - Document commit (set `opts.commit_hash`)
- `STAGED_CHANGES` - Document staged files
- `CURRENT_CHANGES` - Document all uncommitted changes

#### Save Generated Content
```cpp
AIIntegrationService::SaveToFile(content, "output.md");
```

#### Check Status
```cpp
if (AIIntegrationService::IsInitialized()) { /* ready to use */ }
if (AIIntegrationService::CheckInternetConnection()) { /* online */ }
```

---

## 🧵 Threading Example

**Always run AI operations in separate threads!**

```cpp
std::thread([&]() {
    std::string result = AIIntegrationService::GenerateCommitMessage();
    // Update UI from main thread after this completes
}).detach();
```

---

## 📂 File Structure

```
AI_Services/
├── ApiClient.h/cpp          (Low-level HTTP)
├── GeminiAI.h/cpp           (Gemini API wrapper)
├── GitChangeAnalyzer.h/cpp  (Git diff analysis)
├── AISettings.h/cpp         (Config management)
├── AIIntegrationService.h/cpp (Main API)
├── GuiIntegrationExample.h  (GUI examples)
└── AI_INTEGRATION_GUIDE.md  (Full documentation)
```

---

## ⚙️ Configuration

### API Key Storage
File: `ai_settings.config`
```ini
gemini_api_key=AIza...your...key...
ai_enabled=true
```

### Automatic Loading
```cpp
AISettings::Initialize();  // Loads from ai_settings.config
std::string key = AISettings::GetGeminiApiKey();
AIIntegrationService::Initialize(key);
```

---

## 🎯 Common Tasks

### Task 1: Auto-generate Commit Message in GUI
```cpp
if (ImGui::Button("Generate Commit (AI)")) {
    std::thread([&]() {
        std::string msg = AIIntegrationService::GenerateCommitMessage(g_state.current_branch);
        strcpy_s(g_state.commit_message_buf, msg.c_str());
    }).detach();
}
```

### Task 2: Generate Full Code Documentation
```cpp
if (ImGui::Button("Document This File")) {
    std::thread([&]() {
        DocumentationOptions opts;
        opts.type = DocumentationOptions::DocType::FULL_PROGRAM;
        opts.target_file = "GuiMain.cpp";

        std::string doc = AIIntegrationService::GenerateDocumentation(opts);
        AIIntegrationService::SaveToFile(doc, "GuiMain_Documentation.md");
    }).detach();
}
```

### Task 3: Document Specific Commit
```cpp
if (ImGui::Button("Document Commit")) {
    std::thread([&]() {
        DocumentationOptions opts;
        opts.type = DocumentationOptions::DocType::COMMIT_CHANGES;
        opts.commit_hash = "abc1234";

        std::string doc = AIIntegrationService::GenerateDocumentation(opts);
        AIIntegrationService::SaveToFile(doc, "Commit_abc1234_Changes.md");
    }).detach();
}
```

---

## ✅ Error Handling

```cpp
std::string result = AIIntegrationService::GenerateCommitMessage();

// Check for errors
if (result.find("[ERROR]") != std::string::npos) {
    std::cerr << "Error: " << result << "\n";
} 
else if (result.find("[INFO]") != std::string::npos) {
    std::cout << "Info: " << result << "\n";
} 
else {
    // Success! Use result
    std::cout << "Generated: " << result << "\n";
}
```

---

## 🔧 Dependencies

### Required:
- **CURL** - HTTP requests
  - Windows: `vcpkg install curl:x64-windows`
  - Manual: https://curl.se/download.html

- **nlohmann/json** - JSON parsing (header-only)
  - Windows: `vcpkg install nlohmann-json:x64-windows`
  - Manual: Copy `json.hpp` to includes

### Optional:
- Internet connection (required for API calls)
- ~100MB disk space for dependencies

---

## 📊 Rate Limits (Free Tier)

| Metric | Limit | Status |
|--------|-------|--------|
| Requests/min | 60 | ✓ More than enough |
| Tokens/min | 4M | ✓ More than enough |
| Daily limit | None | ✓ Unlimited |
| Cost | Free | ✓ Forever free |

---

## 🐛 Troubleshooting

| Problem | Solution |
|---------|----------|
| "API key not initialized" | Call `AIIntegrationService::Initialize(key)` first |
| "Internet not available" | Check connection, try `ping google.com` |
| "Unexpected response format" | Verify API key, check Gemini API status |
| "Cannot open file" | Check directory permissions, disk space |
| CURL errors | Ensure libcurl is properly linked |

---

## 🎓 Learning Resources

- **Gemini API Docs**: https://ai.google.dev/
- **CURL Docs**: https://curl.se/docs/
- **nlohmann/json**: https://json.nlohmann.me/

---

## 📝 Example GUI Integration

```cpp
// In your AppState struct
struct AppState {
    char ai_api_key[512] = "";
    bool ai_initialized = false;
    std::string ai_status = "";
};

// In your main loop
if (ImGui::InputText("##apikey", g_state.ai_api_key, sizeof(g_state.ai_api_key))) {
    if (strlen(g_state.ai_api_key) > 30) {
        g_state.ai_initialized = AIIntegrationService::Initialize(g_state.ai_api_key);
        g_state.ai_status = g_state.ai_initialized ? "✓ Ready" : "✗ Failed";
    }
}

// Use in buttons
if (ImGui::Button("Generate Message")) {
    if (!g_state.ai_initialized) {
        g_state.ai_status = "Configure API key first!";
    } else {
        std::thread([&]() {
            g_state.ai_status = AIIntegrationService::GenerateCommitMessage();
        }).detach();
    }
}

ImGui::Text("%s", g_state.ai_status.c_str());
```

---

## 🔐 Security Tips

1. ✓ Never commit `ai_settings.config` to git
2. ✓ Add to `.gitignore`: `ai_settings.config`
3. ✓ Never hardcode API keys in source
4. ✓ Store keys in environment variables for production
5. ✓ Rotate keys periodically

---

## 🚀 Next Steps

1. Read full guide: `AI_Services/AI_INTEGRATION_GUIDE.md`
2. Check examples: `AI_Services/GuiIntegrationExample.h`
3. Update CMakeLists.txt with AI services
4. Install dependencies (CURL, nlohmann_json)
5. Test with a simple button in GUI

---

**Version**: 1.0  
**Last Updated**: 2024  
**Support**: Check AI_INTEGRATION_GUIDE.md for detailed help
