# pragma once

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
                        "4. View Settings\n"
                        "5. Exit\n\n"
                        "Enter your choice: ";
            }
            else
            {
                cout << "\nWhat do you wanna do?\n\n"
                        "1. Initialize Git-Buddy\n"
                        "2. Use CLI\n"
                        "3. View Settings\n"
                        "4. Exit\n\n"
                        "Enter your choice: ";
            }

            getline(cin, Choice);
        }

        static void View_Settings(vector<string> GitBuddy_Settings, string& Choice)
        {
            cout << "\nAuto Push Enabled: " << (GitBuddy_Settings[0] == "0" ? "NO" : "YES")
                 << "\nAuto Push Delay: " << GitBuddy_Settings[1]
                 << "\nInstant Pull Enabled: " << (GitBuddy_Settings[2] == "0" ? "NO" : "YES")
                 << "\nGit Commit Message: " << GitBuddy_Settings[3]
                 << "\n\nDo you wanna change current settings?(Y/N): ";
            
            getline(cin, Choice);
        }

        static void Settings_Menu(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Enable/Disable Auto Push\n"
                    "2. Enable/Disable Instant Pull\n"
                    "3. Change Git Commit Message\n"
                    "4. Go back to view settings\n\n"
                    "Enter your choice: ";

            getline(cin, Choice);
        }

        static void Settings_Menu_01(string& Choice, vector<string> GitBuddy_Settings)
        {
            cout << "\nWhat do you wanna do?\n\n"
                    "1. Continue with default delay duration(Toggle Only)\n"
                    "2. Enter a new delay duration\n\n"
                    "Enter your choice: ";

            getline(cin, Choice);
        }

        static void Settings_Sub_Menu_01(string& Choice)
        {
            cout << "\nEnter your desired delay duration for git push: ";

            getline(cin, Choice);
        }

        static void Settings_Menu_03(string& Choice)
        {
            cout << "\nEnter your desired commit message: ";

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