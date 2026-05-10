#pragma once
#include "Libraries.h"
#include "Command_Hub.h"
#include "../Core/AppState.h"

class Settings
{
public:
    static void Create_Settings_File(AppSettings& settings, bool& Loop)
    {
        std::ifstream Reading_Settings_File("GitBuddy_Settings.txt");

        if (!Reading_Settings_File)
        {
            settings = AppSettings(); // Default values
            Update_Settings_File(settings);
            CMD::Hide_File("GitBuddy_Settings.txt");
            Loop = false;
        }
        Reading_Settings_File.close();
    }

    static void Read_Settings_File(AppSettings& settings)
    {
        std::ifstream Reading_Settings_File("GitBuddy_Settings.txt");
        if (!Reading_Settings_File) return;

        std::string line;
        int counter = 0;
        while (std::getline(Reading_Settings_File, line))
        {
            std::string value = line.substr(line.find(':') + 1);
            value.erase(0, value.find_first_not_of(" "));
            
            switch (counter) {
                case 0: settings.auto_push_enabled = (value == "1"); break;
                case 1: settings.auto_push_delay = std::stoi(value); break;
                case 2: settings.instant_pull_enabled = (value == "1"); break;
                case 3: settings.commit_message = value; break;
                case 4: settings.lcg_with_push = (value == "1"); break;
                case 5: settings.lcg_enabled = (value == "1"); break;
                case 6: settings.lcg_delay = std::stoi(value); break;
                case 7: settings.lcg_path = value; break;
                case 8: settings.push_branch = value; break;
                case 9: settings.pull_branch = value; break;
            }
            counter++;
        }
        Reading_Settings_File.close();
    }

    static void Update_Settings_File(const AppSettings& settings)
    {
        CMD::UnHide_File("GitBuddy_Settings.txt");

        std::ofstream Updating_Settings_File("GitBuddy_Settings.txt");
        Updating_Settings_File << "Auto Push Enabled: " << (settings.auto_push_enabled ? "1" : "0") << "\n"
                               << "Auto Push Delay: " << settings.auto_push_delay << "\n"
                               << "Instant Pull Enabled: " << (settings.instant_pull_enabled ? "1" : "0") << "\n"
                               << "Git Commit Message: " << settings.commit_message << "\n"
                               << "Local Copy Generation with Push: " << (settings.lcg_with_push ? "1" : "0") << "\n"
                               << "Local Copy Generation Enabled: " << (settings.lcg_enabled ? "1" : "0") << "\n"
                               << "Local Copy Generation Delay: " << settings.lcg_delay << "\n"
                               << "Local Copy Generation PWD: " << settings.lcg_path << "\n"
                               << "Push Local Branch: " << settings.push_branch << "\n"
                               << "Pull Remote Branch: " << settings.pull_branch << "\n";

        Updating_Settings_File.close();
        CMD::Hide_File("GitBuddy_Settings.txt");
    }
};