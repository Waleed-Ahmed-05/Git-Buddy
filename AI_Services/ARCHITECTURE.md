# AI Integration Architecture & Visual Guide

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                    GUI Layer (ImGui)                        │
│  ┌──────────────────────────────────────────────────────┐   │
│  │         [AI Features Tab]                            │   │
│  │  • Generate Commit Message                           │   │
│  │  • Generate Documentation                            │   │
│  │  • Configure API Key                                 │   │
│  └──────────────────────────────────────────────────────┘   │
└──────────────────────────┬──────────────────────────────────┘
                           │
┌──────────────────────────▼──────────────────────────────────┐
│          AIIntegrationService (Main API)                    │
│  ┌─────────────────────────────────────────────────────┐   │
│  │ - Initialize(api_key)                              │   │
│  │ - GenerateCommitMessage(branch)                    │   │
│  │ - GenerateDocumentation(options)                   │   │
│  │ - CheckInternetConnection()                        │   │
│  │ - SaveToFile(content, filename)                    │   │
│  └─────────────────────────────────────────────────────┘   │
└──────┬───────────────────────────────────────────────┬──────┘
       │                                               │
       ▼                                               ▼
┌─────────────────┐  ┌──────────────────┐  ┌─────────────────┐
│   GeminiAI      │  │  AISettings      │  │ GitChangeAnalyzer
│                 │  │                  │  │
│ - Generate      │  │ - Store API Key  │  │ - GetModified
│   Commit Msg    │  │ - Load Config    │  │ - GetStaged
│ - Generate Docs │  │ - IsEnabled()    │  │ - GetChanges
└────────┬────────┘  └──────────────────┘  │ - GetDiffs
         │                                  │
         └──────────────┬───────────────────┘
                        │
                        ▼
                ┌──────────────────┐
                │   ApiClient      │
                │                  │
                │ - MakeRequest()  │
                │ - Initialize()   │
                │ - IsOnline()     │
                └────────┬─────────┘
                         │
                         ▼
                  ┌─────────────────┐
                  │  CURL Library   │
                  │  (HTTP Stack)   │
                  └────────┬────────┘
                           │
                           ▼
        ┌──────────────────────────────────┐
        │   Google Gemini API (Cloud)      │
        │   https://generativelanguage...  │
        │   Free Tier: Unlimited           │
        └──────────────────────────────────┘
```

## 🔄 Data Flow - Commit Message Generation

```
User Click
  │
  ▼
┌──────────────────────────────────────┐
│ [Generate Commit Message] Button     │
└────────────┬─────────────────────────┘
             │
             ▼
    ┌───────────────────┐
    │ Check Initialized │
    │ Check Internet    │
    └────────┬──────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ GitChangeAnalyzer::        │
    │ GetFileChangesForAI()      │
    │                            │
    │ Returns:                   │
    │ • Modified: file1.cpp      │
    │ • Added: file2.h           │
    │ • Deleted: old.cpp         │
    └────────┬───────────────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ GeminiAI::                 │
    │ GenerateCommitMessage()    │
    │                            │
    │ Input: List of changes     │
    │ Prompt: Analyze changes    │
    └────────┬───────────────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ ApiClient::MakeRequest()   │
    │                            │
    │ Sends JSON to API:         │
    │ {                          │
    │   "contents": [            │
    │     { "parts":             │
    │       "Analyze changes..." │
    │     }                       │
    │   ]                         │
    │ }                          │
    └────────┬───────────────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ Gemini API (Cloud)         │
    │                            │
    │ Processing...             │
    │ Returns: JSON Response     │
    └────────┬───────────────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ Parse Response JSON        │
    │                            │
    │ Extract: "Add AI          │
    │ integration with Gemini    │
    │ API support"              │
    └────────┬───────────────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ Update GUI Buffer          │
    │ commit_message_buf =       │
    │ "Add AI integration..."    │
    └────────┬───────────────────┘
             │
             ▼
    ┌────────────────────────────┐
    │ Show Status: "✓ Generated" │
    └────────────────────────────┘
```

## 🔄 Data Flow - Documentation Generation

```
User Selection:
  • Full Program → [FilePath]
  • Commit       → [CommitHash]
  • Staged       → [Auto]
         │
         ▼
┌─────────────────────────────────┐
│ DocumentationOptions            │
│ {                               │
│   type: FULL_PROGRAM,           │
│   target_file: "GuiMain.cpp"    │
│ }                               │
└────────┬────────────────────────┘
         │
         ▼
┌─────────────────────────────────┐
│ AIIntegrationService::           │
│ GenerateDocumentation()          │
└────────┬────────────────────────┘
         │
         ├─► If FULL_PROGRAM:
         │   • Read file
         │   • Truncate to 20KB
         │   • Create prompt
         │
         ├─► If COMMIT_CHANGES:
         │   • git show --stat [hash]
         │   • Parse output
         │   • Create prompt
         │
         └─► If STAGED_CHANGES:
             • git diff --cached
             • Parse output
             • Create prompt
         │
         ▼
┌─────────────────────────────────┐
│ GeminiAI::SendRequest()         │
│                                 │
│ Prompt: "Generate               │
│ documentation for the           │
│ following code..."              │
└────────┬────────────────────────┘
         │
         ▼
┌─────────────────────────────────┐
│ API Request → Gemini            │
│ Generate content                │
│ ← Response                       │
└────────┬────────────────────────┘
         │
         ▼
┌─────────────────────────────────┐
│ Parse Response                  │
│                                 │
│ Extract documentation text      │
└────────┬────────────────────────┘
         │
         ▼
┌─────────────────────────────────┐
│ SaveToFile()                    │
│                                 │
│ File: "Documentation_*.md"      │
│ Format: Markdown with timestamp │
└────────┬────────────────────────┘
         │
         ▼
┌─────────────────────────────────┐
│ Return Result                   │
│ "✓ Saved to file..."           │
└─────────────────────────────────┘
```

## 📊 Class Relationships

```
┌────────────────────────┐
│  AIIntegrationService  │  ◄── Main API (Use This!)
│  ────────────────────  │
│  - Initialize()        │
│  - GenerateCommit...() │
│  - GenerateDoc...()    │
│  - IsInitialized()     │
│  - CheckInternet()     │
│  - SaveToFile()        │
└────────────┬───────────┘
             │
      ┌──────┼──────┐
      │      │      │
      ▼      ▼      ▼
    ┌────┐┌─────┐┌──────────────┐
    │Gem-││Settings││GitChangeAnal-│
    │ini ││        ││yzer          │
    │API ││        │└──────────────┘
    └─┬──┘└────┬──┘
      │        │
      │        └──────┐
      │               │
      ▼               ▼
 ┌────────┐      ┌───────────┐
 │ApiCli- │      │System::   │
 │ent     │      │git/shell  │
 └───┬────┘      └─────┬─────┘
     │                 │
     ▼                 ▼
┌──────────┐      ┌─────────┐
│CURL Lib  │      │Git Cmds │
└──────────┘      └─────────┘
     │                 │
     └────────┬────────┘
              │
              ▼
         ┌─────────────┐
         │  Windows   │
         │  Network   │
         └──────┬──────┘
                │
                ▼
         ┌──────────────┐
         │ Gemini API   │
         │ (Cloud)      │
         └──────────────┘
```

## 🎨 GUI Integration Layout

```
┌─────────────────────────────────────────────────────────┐
│                                                         │
│  ┌─ MENU BAR ────────────────────────────────────────┐ │
│  │ File Edit View Repository Branch Help            │ │
│  └────────────────────────────────────────────────────┘ │
│                                                         │
│  ┌─ SIDEBAR ──────┬─ MAIN CONTENT ────────────────────┐ │
│  │                │                                   │ │
│  │ • Start        │  AI-Powered Features              │ │
│  │ • Repo Parser  │  ────────────────────             │ │
│  │ • Settings     │  ✓ 1. Configure Gemini API        │ │
│  │ • AI Features  │    [Paste API Key] [Save]         │ │
│  │   (NEW!)       │                                   │ │
│  │                │  ✓ 2. Generate Commit Message     │ │
│  │                │    [✨ Generate] Status: ✓        │ │
│  │                │                                   │ │
│  │                │  ✓ 3. Generate Documentation      │ │
│  │                │    ◯ Full Program                 │ │
│  │                │    ◯ Commit Changes               │ │
│  │                │    ◯ Staged Changes               │ │
│  │                │    [📄 Generate]                  │ │
│  │                │                                   │ │
│  │                │  Preview:                         │ │
│  │                │  "File: GuiMain.cpp               │ │
│  │                │   Overview: ...                   │ │
│  │                │   [Saved to: ...]"                │ │
│  │                │                                   │ │
│  └────────────────┴───────────────────────────────────┘ │
│                                                         │
│  ┌─ COMMIT PANEL ─────────────────────────────────────┐ │
│  │ Summary: [                                      ]   │ │
│  │ Description: [                                  ]   │ │
│  │                                                   │ │
│  │ [Commit] [Stash] [Clear]                          │ │
│  └───────────────────────────────────────────────────┘ │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

## 🔌 Integration Points

### Point 1: AppState (Data)
```cpp
struct AppState {
    // Existing...

    // AI Features
    char ai_api_key[512];
    bool ai_initialized;
    std::string ai_status_message;
};
```

### Point 2: Sidebar (Navigation)
```cpp
RenderNavButton("AI Features", 4);  // Add new tab
```

### Point 3: Main Content (Rendering)
```cpp
else if (g_state.selected_view == 4) {
    // Render AI Features tab
}
```

### Point 4: Initialization (Setup)
```cpp
AISettings::Initialize();
AIIntegrationService::Initialize(api_key);
```

## 📈 Processing Timeline

```
T=0ms   ┌─ User clicks button
        │
T=10ms  ├─ Check initialization
        │
T=20ms  ├─ Launch background thread
        │
T=30ms  ├─ Collect git changes
        │
T=50ms  ├─ Create AI prompt
        │
T=100ms ├─ Establish HTTP connection
        │
T=200ms ├─ Send request to Gemini API
        │
T=500ms ├─ Wait for API response
        │  (Network latency: 300-1000ms)
        │
T=2000ms├─ Receive and parse response
        │
T=2100ms├─ Update UI buffer
        │
T=2110ms└─ Update status message

✓ Complete (non-blocking UI)
```

## 🧵 Threading Model

```
Main Thread                     Background Thread
├─ GUI Rendering               │
├─ Event Handling              │
│                              │
│  User clicks button           │
│         │                     │
│         └─ Spawn thread ────────► AI Operation
│                              │
│  Continue rendering          │   - Collect changes
│  (NO FREEZE)                 │   - Call API
│                              │   - Parse response
│                              │   - (No GUI calls)
│                              │
│                              │   Complete
│  Update buffer from main     │◄──┘
│  thread when ready           │
└──────────────────────────────┘
```

## 🔐 Data Flow Diagram

```
┌─────────────────┐
│   User Input    │
│   • API Key     │
│   • File Path   │
│   • Commit Hash │
└────────┬────────┘
         │
         ▼
    ┌─────────────────────┐
    │ AISettings::        │
    │ SetGeminiApiKey()   │
    │ (Saves to config)   │
    └────────┬────────────┘
             │
             ▼
    ┌────────────────────────┐
    │ API Key Storage        │
    │ (ai_settings.config)   │
    │ [ENCRYPTED in future]  │
    └────────┬───────────────┘
             │
             ▼
    ┌────────────────────────┐
    │ AIIntegrationService   │
    │ Initialize(key)        │
    └────────┬───────────────┘
             │
             ▼
    ┌────────────────────────┐
    │ GeminiAI::Initialize() │
    │ ApiClient::Initialize()│
    └────────┬───────────────┘
             │
             ▼
    ┌────────────────────────┐
    │ Ready for AI Requests  │
    └────────────────────────┘
```

## 📊 Error Handling Flow

```
API Request
    │
    ├─ No Internet?
    │  └─ [ERROR] Internet connection not available
    │
    ├─ API Key Invalid?
    │  └─ [ERROR] Invalid API key format
    │
    ├─ Network Timeout?
    │  └─ [ERROR] Request timeout (check internet)
    │
    ├─ Rate Limited?
    │  └─ [ERROR] API rate limit exceeded
    │
    ├─ Invalid Response?
    │  └─ [ERROR] Unexpected response format
    │
    ├─ File Not Found?
    │  └─ [ERROR] Cannot open file...
    │
    └─ Success!
       └─ Return generated content
```

## 🎯 Feature Coverage

```
┌──────────────────────────────────────────────────────┐
│ AI Integration Service                               │
├──────────────────────────────────────────────────────┤
│                                                      │
│  ✅ Auto-commit messages                             │
│  ✅ Full code documentation                          │
│  ✅ Commit change documentation                      │
│  ✅ Staged changes documentation                     │
│  ✅ API key management                               │
│  ✅ Internet connectivity checking                   │
│  ✅ Error handling & logging                         │
│  ✅ Threading support                                │
│  ✅ File I/O operations                              │
│  ✅ JSON parsing                                     │
│                                                      │
│  🔄 Git integration (via GitChangeAnalyzer)          │
│  🔄 API communication (via ApiClient)                │
│  🔄 Gemini API support (native)                      │
│                                                      │
└──────────────────────────────────────────────────────┘
```

---

This architecture provides a clean, modular, and maintainable system for AI integration in Git Buddy!
