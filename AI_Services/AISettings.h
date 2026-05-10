#pragma once

#include <string>

class AISettings
{
public:
    // Initialize AI settings from config file
    static void Initialize();

    // Get Gemini API key from settings
    static std::string GetGeminiApiKey();

    // Set Gemini API key and save to config
    static bool SetGeminiApiKey(const std::string& api_key);

    // Check if AI features are enabled
    static bool IsAIEnabled();

    // Enable/Disable AI features
    static void SetAIEnabled(bool enabled);

    // Get AI settings file path
    static std::string GetSettingsFilePath();

private:
    static std::string s_api_key;
    static bool s_ai_enabled;
    static const std::string CONFIG_FILE;

    static void LoadSettingsFromFile();
    static void SaveSettingsToFile();
};
