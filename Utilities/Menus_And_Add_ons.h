# pragma once

class Menus
{
    public:

        static void Main_Menu(string& Choice)
        {
            vector<string> Options;

            if(!CMD::Is_Git_Initialized())
            {
                Options =
                {
                    "Initialize Git-Buddy",
                    "Configure Github",
                    "Use CLI",
                    "Use Repo Sparser",
                    "View Settings",
                    "Exit"
                };
            }
            else
            {
                Options =
                {
                    "Initialize Git-Buddy",
                    "Use CLI",
                    "Use Repo Sparser",
                    "View Settings",
                    "Exit"
                };
            }

            int Result = -1;

            while(Result == -1)    // loop on ESC - there is nowhere to go back to
            {
                Result = Navigator::Arrow_Menu(Options, "What do you wanna do?", {"Git-Buddy"});
            }

            Choice = to_string(Result + 1);
        }

        static void View_Settings(vector<string> GitBuddy_Settings, string& Choice)
        {
            cout << "\n" << Navigator::PAD << "  \033[90m----------------------------------------------------\033[0m\n";
            cout << Navigator::PAD << "  \033[96mActive Configuration\033[0m\n";
            cout << Navigator::PAD << "  \033[90m----------------------------------------------------\033[0m\n\n";

            auto Badge = [](const string& val) -> string {
                return (val == "1")
                    ? "\033[92m[* ON ]\033[0m"
                    : "\033[90m[  OFF]\033[0m";
            };

            cout << Navigator::PAD << "  Auto Push           " << Badge(GitBuddy_Settings[0])
                 << "  \033[90mDelay: " << GitBuddy_Settings[1]
                 << (GitBuddy_Settings[1] == "1" ? " min" : " mins") << "\033[0m\n";

            cout << Navigator::PAD << "  Instant Pull        " << Badge(GitBuddy_Settings[2]) << "\n";

            cout << Navigator::PAD << "  Commit Message      \033[90m\"" << GitBuddy_Settings[3] << "\"\033[0m\n";

            cout << Navigator::PAD << "  Local Copy (Push)   " << Badge(GitBuddy_Settings[4]) << "\n";

            cout << Navigator::PAD << "  Local Copy (Delay)  " << Badge(GitBuddy_Settings[5])
                 << "  \033[90mDelay: " << GitBuddy_Settings[6]
                 << (GitBuddy_Settings[6] == "1" ? " min" : " mins") << "\033[0m\n";

            cout << Navigator::PAD << "  Backup PWD          \033[90m" << GitBuddy_Settings[7] << "\033[0m\n";

            cout << "\n" << Navigator::PAD << "  \033[90m----------------------------------------------------\033[0m\n\n";

            bool Result = Navigator::Arrow_Toggle(
                "Do you wanna change current settings?",
                {"Git-Buddy", "Settings"}
            );

            Choice = Result ? "Y" : "N";
        }

        static void Settings_Menu(string& Choice, const vector<string>& S = {})
        {
            auto OnOff = [&](int idx) -> string {
                if(S.empty()) return "";
                return (S[idx] == "1") ? "  \033[92m[* ON ]\033[0m" : "  \033[90m[  OFF]\033[0m";
            };

            vector<string> Options;

            if(S.empty())
            {
                vector<string> tmp =
                {
                    "Enable/Disable Auto Push",
                    "Enable/Disable Instant Pull",
                    "Change Git Commit Message",
                    "Enable/Disable Local Copy Generation",
                    "Change Local Copy Generation PWD",
                    "Go Back to View Settings"
                };
                Options = tmp;
            }
            else
            {
                vector<string> tmp;
                tmp.push_back(string("Auto Push            ") + OnOff(0) + "  \033[90mDelay: " + S[1] + (S[1]=="1"?" min":" mins") + "\033[0m");
                tmp.push_back(string("Instant Pull         ") + OnOff(2));
                tmp.push_back(string("Commit Message       \033[90m\"") + S[3] + "\"\033[0m");
                tmp.push_back(string("Local Copy           ") + ((S[4]=="1"||S[5]=="1") ? string("\033[92m[* ON ]\033[0m") : string("\033[90m[  OFF]\033[0m"))
                                               + "  \033[90m" + (S[4]=="1"?"with Push":"with Delay") + "\033[0m");
                tmp.push_back(string("Backup PWD           \033[90m") + S[7] + "\033[0m");
                tmp.push_back(string("Go Back to View Settings"));
                Options = tmp;
            }

            int Result = Navigator::Arrow_Menu(
                Options,
                "What do you wanna do?",
                {"Git-Buddy", "Settings"}
            );

            if(Result == -1)
                Choice = "6";
            else
                Choice = to_string(Result + 1);
        }

        static void Settings_Menu_01(string& Choice)
        {
            vector<string> Options =
            {
                "Continue with default delay duration (Toggle Only)",
                "Enter a new delay duration"
            };

            int Result = Navigator::Arrow_Menu(
                Options,
                "What do you wanna do?",
                {"Git-Buddy", "Settings", "Local Copy Generation"}
            );

            if(Result == -1)
                Choice = "0";
            else
                Choice = to_string(Result + 1);
        }

        static void Settings_Sub_Menu_01(string& Choice, bool Status)
        {
            cout << "\n" << Navigator::PAD << "  \033[97mEnter your desired delay duration for ";

            if(Status)
                cout << "git push\033[0m: ";
            else
                cout << "local copy generation\033[0m: ";

            getline(cin, Choice);
        }

        static void Settings_Menu_03(string& Choice)
        {
            cout << "\n" << Navigator::PAD << "  \033[97mEnter your desired commit message\033[0m: ";
            getline(cin, Choice);
        }

        static void Settings_Menu_04(string& Choice)
        {
            vector<string> Options =
            {
                "Enable with Git Push",
                "Enable with Delay Duration"
            };

            int Result = Navigator::Arrow_Menu(
                Options,
                "What do you wanna do?",
                {"Git-Buddy", "Settings", "Local Copy Generation"}
            );

            if(Result == -1)
                Choice = "0";
            else
                Choice = to_string(Result + 1);
        }

        static void Settings_Menu_05(string& Choice)
        {
            cout << "\n" << Navigator::PAD << "  \033[97mEnter a PWD for Local Copy Generation\033[0m: ";
            getline(cin, Choice);
        }

        static void Get_CLI_Command(string& Choice)
        {
            cout << "\033[96m" << Navigator::PAD << ">>>>>\033[0m ";
            getline(cin, Choice);
        }
};

class Add_ons
{
    public:

        static void Invalid()
        {
            cout << "\n" << Navigator::PAD << "  \033[91m[ERR] INVALID INPUT\033[0m"
                 << "\n" << Navigator::PAD << "  \033[90m  ->  Please select a valid option from the menu.\033[0m\n";
        }

        static void Invalid_PWD()
        {
            cout << "\n" << Navigator::PAD << "  \033[91m[ERR] INVALID DIRECTORY PATH\033[0m"
                 << "\n" << Navigator::PAD << "  \033[90m  ->  Go to: Settings > Change Local Copy Generation PWD\033[0m\n";
        }

        static void Network_Not_Found()
        {
            cout << "\n" << Navigator::PAD << "  \033[91m[ERR] NETWORK CONNECTION NOT ESTABLISHED\033[0m"
                 << "\n" << Navigator::PAD << "  \033[90m  ->  Check your internet connection and try again.\033[0m\n";
        }

        static void No_Respsitory_Initialized()
        {
            cout << "\n" << Navigator::PAD << "  \033[91m[ERR] NO EXISTING GIT REPOSITORY FOUND\033[0m";
                 
        }
        static void No_Repository_Found()
        {
            cout << "\n" << Navigator::PAD << "  \033[91m[ERR] NO REMOTE REPOSITORY FOUND WITH THESE CREDENTIALS\033[0m";
                 
        }

        static void No_Automation_Found()
        {
            cout << "\n" << Navigator::PAD << "  \033[91m[ERR] NO AUTOMATION HAS BEEN CONFIGURED\033[0m"
                 << "\n" << Navigator::PAD << "  \033[90m  ->  Go to: Settings > Enable Auto Push or Enable Instant Pull\033[0m\n"
                 << Navigator::PAD << "  \033[90m  ->  Then return here to start automation.\033[0m\n";
        }

        static void Repository_Initialized()
        {
            cout << "\n" << Navigator::PAD << "  \033[92m[OK] GITHUB REPOSITORY INITIALIZED SUCCESSFULLY\033[0m\n";
        }

        static void Margin()
        {
            cout << "\n" << Navigator::PAD << "  \033[90m----------------------------------------------------------\033[0m\n";
        }

        static void Section_Header(const string& Title)
        {
            int width = 58;
            int pad   = (width - (int)Title.size()) / 2;
            string border(width, '=');

            cout << "\n" << Navigator::PAD << "  \033[90m+" << border << "+\033[0m\n";
            cout << Navigator::PAD << "  \033[90m|\033[0m" << string(pad, ' ')
                 << "\033[96m" << Title << "\033[0m"
                 << string(width - pad - (int)Title.size(), ' ')
                 << "\033[90m|\033[0m\n";
            cout << Navigator::PAD << "  \033[90m+" << border << "+\033[0m\n";
        }
};
