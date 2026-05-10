#include "AISettings.h"
#include <fstream>
#include <iostream>
#include <sstream>

std::string AISettings::s_api_key = "";
bool AISettings::s_ai_enabled = false;
const std::string AISettings::CONFIG_FILE = "ai_settings.config";

std::string AISettings::GetSettingsFilePath()
{
    return CONFIG_FILE;
}

void AISettings::Initialize()
{
    LoadSettingsFromFile();
}

void AISettings::LoadSettingsFromFile()
{
    std::ifstream file(CONFIG_FILE);

    if (!file.is_open())
    {
        std::cout << "[AISettings] Config file not found. Creating default...\n";
        s_api_key = "";
        s_ai_enabled = false;
        SaveSettingsToFile();
        return;
    }

    std::string line;
    while (std::getline(file, line))
    {
        if (line.empty() || line[0] == '#') continue;

        size_t delimiter_pos = line.find('=');
        if (delimiter_pos == std::string::npos) continue;

        std::string key = line.substr(0, delimiter_pos);
        std::string value = line.substr(delimiter_pos + 1);

        // Trim whitespace
        key.erase(0, key.find_first_not_of(" \t"));
        key.erase(key.find_last_not_of(" \t") + 1);
        value.erase(0, value.find_first_not_of(" \t"));
        value.erase(value.find_last_not_of(" \t") + 1);

        if (key == "gemini_api_key")
        {
            s_api_key = value;
        }
        else if (key == "ai_enabled")
        {
            s_ai_enabled = (value == "true" || value == "1");
        }
    }

    file.close();
}

void AISettings::SaveSettingsToFile()
{
    std::ofstream file(CONFIG_FILE);

    if (!file.is_open())
    {
        std::cerr << "[AISettings] Error: Cannot write to config file\n";
        return;
    }

    file << "# AI Integration Settings\n";
    file << "# Gemini API Key: Get from https://ai.google.dev/\n";
    file << "gemini_api_key=" << s_api_key << "\n";
    file << "\n";
    file << "# Enable AI Features (true/false)\n";
    file << "ai_enabled=" << (s_ai_enabled ? "true" : "false") << "\n";

    file.close();

    std::cout << "[AISettings] Settings saved to " << CONFIG_FILE << "\n";
}

std::string AISettings::GetGeminiApiKey()
{
    return s_api_key;
}

bool AISettings::SetGeminiApiKey(const std::string& api_key)
{
    s_api_key = api_key;
    SaveSettingsToFile();
    return true;
}

bool AISettings::IsAIEnabled()
{
    return s_ai_enabled && !s_api_key.empty();
}

void AISettings::SetAIEnabled(bool enabled)
{
    s_ai_enabled = enabled;
    SaveSettingsToFile();
}
