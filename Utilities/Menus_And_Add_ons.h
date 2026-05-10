#pragma once
#include <iostream>
#include <string>
#include <vector>
#include "Command_Hub.h"

using namespace std;

class Menus
{
    public:

        static void Main_Menu(string& Choice)
        {
            if(!CMD::Is_Git_Initialized())
            {
                cout << "\nWhat do you wanna do?\n\n"
                        "1. Initialize Git-Buddy\n"
                        "2. Configure Github\n"
                        "3. Use CLI\n"
                        "4. Use Repo Sparser\n"
                        "5. View Settings\n"
                        "6. Exit\n\n"
                        "Enter your choice: ";
            }
            else
            {
                cout << "\nWhat do you wanna do?\n\n"
                        "1. Initialize Git-Buddy\n"
                        "2. Use CLI\n"
                        "3. Use Repo Sparser\n"
                        "4. View Settings\n"
                        "5. Exit\n\n"
                        "Enter your choice: ";
            }

            getline(cin, Choice);
        }

        static void View_Settings(vector<string> GitBuddy_Settings, string& Choice)
        {
            cout << "\nAuto Push Enabled: " << (GitBuddy_Settings[0] == "0" ? "NO" : "YES")
                 << "\nAuto Push Delay: " << GitBuddy_Settings[1] << (GitBuddy_Settings[1] == "1" ? " min" : " mins")
                 << "\nInstant Pull Enabled: " << (GitBuddy_Settings[2] == "0" ? "NO" : "YES")
                 << "\nGit Commit Message: " << GitBuddy_Settings[3]
                 << "\nLocal Copy Generation with Push: " << (GitBuddy_Settings[4] == "0" ? "NO" : "YES")
                 << "\nLocal Copy Generation Enabled: " << (GitBuddy_Settings[5] == "0" ? "NO" : "YES")
                 << "\nLocal Copy Generation Delay: " << GitBuddy_Settings[6] << (GitBuddy_Settings[6] == "1" ? " min" : " mins")
                 << "\nLocal Copy Generation PWD: " << GitBuddy_Settings[7]
                 << "\n\nDo you wanna change current settings?(Y/N): ";
            
            getline(cin, Choice);
        }

        static void Settings_Menu(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Enable/Disable Auto Push\n"
                    "2. Enable/Disable Instant Pull\n"
                    "3. Change Git Commit Message\n"
                    "4. Enable/Disable Local Copy Generation\n"
                    "5. Change Local Copy Generation PWD\n"
                    "6. Go back to view settings\n\n"
                    "Enter your choice: ";

            getline(cin, Choice);
        }

        static void Settings_Menu_01(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Continue with default delay duration(Toggle Only)\n"
                    "2. Enter a new delay duration\n\n"
                    "Enter your choice: ";

            getline(cin, Choice);
        }

        static void Settings_Sub_Menu_01(string& Choice, bool Status)
        {
            cout << "\nEnter your desired delay duration for ";

            if(Status)
            {
                cout << "git push: ";
            }
            else
            {
                cout << "local copy generation: ";
            }

            getline(cin, Choice);
        }

        static void Settings_Menu_03(string& Choice)
        {
            cout << "\nEnter your desired commit message: ";
            getline(cin, Choice);
        }

        static void Settings_Menu_04(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Enable with Git Push\n"
                    "2. Enable with Delay Duration\n\n"
                    "Enter your choice: ";

            getline(cin, Choice);
        }

        static void Settings_Menu_05(string& Choice)
        {
            cout << "Enter a PWD for Local Copy Generation: ";
            getline(cin, Choice);
        }

        static void Get_CLI_Command(string& Choice)
        {
            cout << ">>>>> ";
            getline(cin, Choice);
        }
};

class Add_ons
{
    public:

        static void Invalid()
        {
            cout << "! ! ! INVALID INPUT ! ! !";
        }

        static void Invalid_PWD()
        {
            cout << "! ! ! INVALID PWD DIRECTORY ! ! !";
        }

        static void Network_Not_Found()
        {
            cout << "! ! ! NETWORK CONNECTION NOT ESTABLISHED ! ! !";
        }

        static void No_Respsitory_Initialized()
        {
            cout << "! ! ! NO EXISTING GIT REPOSITORY FOUND ! ! !";
        }

        static void Repository_Initialized()
        {
            cout << "! ! ! A GITHUB REPOSITORY HAS BEEN INITIALIZED ! ! !";
        }

        static void No_Automation_Found()
        {
            cout << "! ! ! NO AUTOMATION HAS BEEN INITIALIZED IN THE SETTINGS ! ! !";
        }

        static void Margin()
        {
            cout << "\n---------------------------------------------------------------------\n";
        }
};