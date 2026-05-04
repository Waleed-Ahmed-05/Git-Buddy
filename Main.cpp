#include "Utilities/Libraries.h"
#include "Utilities/Command_Hub.h"
#include "Utilities/Menus_And_Add_ons.h"
#include "Utilities/Installation_And_Configuration.h"
#include "Utilities/Settings.h"

#include "Git_Auto_Sync.h"
#include "Local_Copy_Generation.h"
#include "Repo_Sparser.h"

int main()
{
    
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    string Choice;

    int Counter;

    bool Loop = true;

    vector<string> Github_Credentials(5);
    vector<string> GitBuddy_Settings(8);

    Installation::Ensure_Git_Installation();

    atomic<bool> Termination_Status{true};

    Settings::Create_Settings_File(GitBuddy_Settings, Loop);

    if(Loop)
    {
        Settings::Read_Settings_File(GitBuddy_Settings, Choice, Counter);
    }

    
    {
        // Enable ANSI before we print the splash (Navigator enables it
        // lazily on first Arrow_Menu call; we need it here earlier).
        HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
        DWORD  m = 0;
        GetConsoleMode(h, &m);
        SetConsoleMode(h, m | ENABLE_VIRTUAL_TERMINAL_PROCESSING);

        Navigator::Show_Header();
        Navigator::Pause();
    }
    

    while(1)
    {
        Menus::Main_Menu(Choice);

        if(Choice == "1")
        {
            Navigator::Show_Header("Automation Status", {"Git-Buddy", "Automation"});

            // Briefly display what automations are enabled before starting
            auto Badge = [](const string& val) -> string {
                return (val == "1") ? "\033[92m[* ON ]\033[0m" : "\033[90m[  OFF]\033[0m";
            };

            cout << "\n" << Navigator::PAD << "  Active Automations:\n\n";
            cout << Navigator::PAD << "  Auto Push           " << Badge(GitBuddy_Settings[0])
                 << "  \033[90mDelay: " << GitBuddy_Settings[1]
                 << (GitBuddy_Settings[1] == "1" ? " min" : " mins") << "\033[0m\n";
            cout << Navigator::PAD << "  Instant Pull        " << Badge(GitBuddy_Settings[2]) << "\n";
            cout << Navigator::PAD << "  Local Copy (Push)   " << Badge(GitBuddy_Settings[4]) << "\n";
            cout << Navigator::PAD << "  Local Copy (Delay)  " << Badge(GitBuddy_Settings[5])
                 << "  \033[90mDelay: " << GitBuddy_Settings[6]
                 << (GitBuddy_Settings[6] == "1" ? " min" : " mins") << "\033[0m\n";
            cout << Navigator::PAD << "  Backup PWD          \033[90m" << GitBuddy_Settings[7] << "\033[0m\n\n";

            if(GitBuddy_Settings[7] == "NO PWD DEFINED" && (GitBuddy_Settings[4] == "1" || GitBuddy_Settings[5] == "1"))
            {
                Add_ons::Invalid_PWD();
                Navigator::Pause();
            }
            else if(CMD::Is_Git_Initialized() && (GitBuddy_Settings[0] == "1" || GitBuddy_Settings[2] == "1"))
            {
                Termination_Status = true;
                
                thread Terminator([&Termination_Status](){Termination::Terminate_Thread(Termination_Status);});
                Terminator.detach();

                if(GitBuddy_Settings[5] == "1" && GitBuddy_Settings[4] == "0")
                {
                    thread LCG([](vector<string> GitBuddy_Settings, string Choice, int Counter, atomic<bool>& Termination_Status){Automation::LCG_Thread(GitBuddy_Settings, Choice, Counter, Termination_Status);}, GitBuddy_Settings, Choice, Counter, ref(Termination_Status));
                    LCG.detach();
                }

                Automation::Git_Auto_Sync(GitBuddy_Settings, Termination_Status, Counter, Choice);
            }
            else if(GitBuddy_Settings[5] == "1" && GitBuddy_Settings[4] == "0" && GitBuddy_Settings[0] == "0")
            {
                Termination_Status = true;
                
                thread Terminator([&Termination_Status](){Termination::Terminate_Thread(Termination_Status);});
                Terminator.detach();

                Automation::LCG_Thread(GitBuddy_Settings, Choice, Counter, Termination_Status);
            }
            else if(GitBuddy_Settings[0] == "0" && GitBuddy_Settings[2] == "0" && (GitBuddy_Settings[4] == "0" || GitBuddy_Settings[5] == "0"))
            {
                Add_ons::No_Automation_Found();
                Navigator::Pause();
            }
            else
            {
                Add_ons::No_Respsitory_Initialized();
                Navigator::Pause();
            }
        }
        else if(Choice == "2" && !CMD::Is_Git_Initialized())
        {
            Loop = true;

            Navigator::Show_Header("Configure GitHub", {"Git-Buddy", "Configure GitHub"});
            Configuration::Get_GitHub_Credentials(Github_Credentials, Choice, Loop);
            Configuration::Configure_Github(Github_Credentials);
        }
        else if((Choice == "3" && !CMD::Is_Git_Initialized()) || (Choice == "2" && CMD::Is_Git_Initialized()))
        {
            Navigator::Show_Header("Command Line Interface", {"Git-Buddy", "Use CLI"});
            while(1)
            {
                Menus::Get_CLI_Command(Choice);

                if(Choice == "exit")
                {
                    break;
                }
                else
                {
                    CMD::Execute_CLI_Command(Choice);
                }
            }
        }
        else if((Choice == "4" && !CMD::Is_Git_Initialized()) || (Choice == "3" && CMD::Is_Git_Initialized()))
        {
            Loop = true;

            Navigator::Show_Header("Repo Sparser", {"Git-Buddy", "Repo Sparser"});
            Sparsing::Configure_Data_Sparser(Github_Credentials, Choice, Loop);
            Sparsing::Initialize_Data_Sparser(Github_Credentials);

            Navigator::Pause();
        }
        else if((Choice == "5" && !CMD::Is_Git_Initialized()) || (Choice == "4" && CMD::Is_Git_Initialized()))
        {
            while(1)
            {
                Navigator::Show_Header("View Settings", {"Git-Buddy", "View Settings"});
                Menus::View_Settings(GitBuddy_Settings, Choice);

                if(Choice == "Y" || Choice == "y")
                {
                    while(1)
                    {
                        Navigator::Show_Header("Settings Menu", {"Git-Buddy", "Settings"});
                        Menus::Settings_Menu(Choice, GitBuddy_Settings);

                        if(Choice == "1")
                        {
                            if(GitBuddy_Settings[0] == "0")
                            {
                                GitBuddy_Settings[0] = "1";
                            }
                            else
                            {
                                GitBuddy_Settings[0] = "0";
                            }
                            
                            while(GitBuddy_Settings[0] == "1")
                            {
                                Menus::Settings_Menu_01(Choice);
                                
                                if(Choice == "1")
                                {
                                    break;
                                }
                                else if(Choice == "2")
                                {
                                    while(1)
                                    {
                                        Menus::Settings_Sub_Menu_01(Choice, true);

                                        Choice.erase(remove(Choice.begin(), Choice.end(), ' '), Choice.end());

                                        istringstream Is_Integer(Choice);

                                        Is_Integer >> Counter;

                                        if(!Is_Integer.fail() && Is_Integer.eof())
                                        {
                                            break;
                                        }
                                        else
                                        {
                                            Add_ons::Invalid();
                                            Navigator::Pause();
                                        }
                                    }

                                    GitBuddy_Settings[1] = Choice;

                                    break;
                                }
                                else if(Choice == "0")  // ESC: undo toggle, go back to Settings_Menu
                                {
                                    GitBuddy_Settings[0] = "0";
                                    break;
                                }
                                else
                                {
                                    Add_ons::Invalid();
                                    Navigator::Pause();
                                }
                            }

                            if(Choice != "0") break;  // skip outer break when going back
                        }
                        else if(Choice == "2")
                        {
                            if(GitBuddy_Settings[2] == "0")
                            {
                                GitBuddy_Settings[2] = "1";
                            }
                            else
                            {
                                GitBuddy_Settings[2] = "0";
                            }

                            break;
                        }
                        else if(Choice == "3")
                        {
                            Menus::Settings_Menu_03(Choice);

                            GitBuddy_Settings[3] = Choice;

                            break;
                        }
                        else if(Choice == "4")
                        {
                            if(GitBuddy_Settings[4] == "1" || GitBuddy_Settings[5] == "1")
                            {
                                GitBuddy_Settings[4] = "0";
                                GitBuddy_Settings[5] = "0";

                                break;
                            }
                            
                            while(GitBuddy_Settings[4] == "0" && GitBuddy_Settings[5] == "0")
                            {
                                Menus::Settings_Menu_04(Choice);

                                if(Choice == "1")
                                {
                                    if(GitBuddy_Settings[4] == "1")
                                    {
                                        GitBuddy_Settings[4] = "0";
                                    }
                                    else
                                    {
                                        GitBuddy_Settings[4] = "1";
                                    }

                                    break;
                                }
                                else if(Choice == "2")
                                {
                                    if(GitBuddy_Settings[5] == "1")
                                    {
                                        GitBuddy_Settings[5] = "0";
                                    }
                                    else
                                    {
                                        GitBuddy_Settings[5] = "1";
                                    }

                                    while(GitBuddy_Settings[5] == "1")
                                    {
                                        Menus::Settings_Menu_01(Choice);

                                        if(Choice == "1")
                                        {
                                            break;
                                        }
                                        else if(Choice == "2")
                                        {
                                            while(1)
                                            {
                                                Menus::Settings_Sub_Menu_01(Choice, false);

                                                Choice.erase(remove(Choice.begin(), Choice.end(), ' '), Choice.end());

                                                istringstream Is_Integer(Choice);

                                                Is_Integer >> Counter;

                                                if(!Is_Integer.fail() && Is_Integer.eof())
                                                {
                                                    break;
                                                }
                                                else
                                                {
                                                    Add_ons::Invalid();
                                                    Navigator::Pause();
                                                }
                                            }

                                            GitBuddy_Settings[6] = Choice;

                                            break;
                                        }
                                        else if(Choice == "0")  // ESC: undo LCG delay enable, go back
                                        {
                                            GitBuddy_Settings[5] = "0";
                                            break;
                                        }
                                        else
                                        {
                                            Add_ons::Invalid();
                                            Navigator::Pause();
                                        }

                                        break;
                                    }

                                    break;
                                }
                                else if(Choice == "0")  // ESC: go back to Settings_Menu
                                {
                                    break;
                                }
                                else
                                {
                                    Add_ons::Invalid();
                                    Navigator::Pause();
                                }
                            }

                            if(Choice != "0") break;  // skip outer break when going back
                        }
                        else if(Choice == "5")
                        {
                            while(1)
                            {
                                Menus::Settings_Menu_05(Choice);
                                
                                if(CMD::Is_PWD_Valid(Choice))
                                {
                                    Add_ons::Invalid();
                                    Navigator::Pause();
                                }
                                else
                                {
                                    break;
                                }
                            }

                            GitBuddy_Settings[7] = Choice;

                            break;
                        }
                        else if(Choice == "6")
                        {
                            break;
                        }
                        else
                        {
                            Add_ons::Invalid();
                            Navigator::Pause();
                        }
                    }

                }
                else if(Choice == "N" || Choice == "n")
                {
                    break;
                }
                else
                {
                    Add_ons::Invalid();
                    Add_ons::Margin();
                }
            }
            
            Settings::Update_Settings_File(GitBuddy_Settings);
        }
        else if((Choice == "6" && !CMD::Is_Git_Initialized()) || (Choice == "5" && CMD::Is_Git_Initialized()))
        {
            break;
        }
        else
        {
            Add_ons::Invalid();
            Navigator::Pause();
        }
    }
}
