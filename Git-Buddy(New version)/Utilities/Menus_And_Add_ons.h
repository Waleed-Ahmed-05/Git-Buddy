# pragma once

#include "Libraries.h"

class Menus
{
    public:

        static void Main_Menu(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Configure Github\n"
                    "2. View Settings\n"
                    "3. Exit\n\n"
                    "Enter your choice: ";
            
            cin >> Choice;
        }

        static void View_Settings(vector<string> GitBuddy_Settings, string& Choice)
        {
            cout << "\nAuto Push Enabled: " << (GitBuddy_Settings[0] == "0" ? "NO" : "YES")
                 << "\nAuto Push Delay: " << GitBuddy_Settings[1]
                 << "\nInstant Pull Enabled: " << (GitBuddy_Settings[2] == "0" ? "NO" : "YES")
                 << "\n\nDo you wanna change current settings?(Y/N): ";
            
            cin >> Choice;
        }

        static void Settings_Menu(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Enable/Disable Auto Push\n"
                    "2. Enable/Disable Instant Pull\n"
                    "3. Go back to view settings\n\n"
                    "Enter your choice: ";

            cin >> Choice;
        }

        static void Settings_Menu_01(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Continue with default delay duration(Toggle Only)\n"
                    "2. Enter a new delay duration\n\n"
                    "Enter your choice: ";

            cin >> Choice;
        }

        static void Settings_Sub_Menu_01(string& Choice)
        {
            cout << "\nEnter your desired delay duration for git pull: ";
            cin >> Choice;
        }
};

class Add_ons
{
    public:

        static void Invalid()
        {
            cout << "! ! ! INVALID INPUT ! ! !";
        }

        static void Margin()
        {
            cout << "\n-------------------------------------------------------------\n";
        }
};