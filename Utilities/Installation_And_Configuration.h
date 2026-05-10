#pragma once
#include "Libraries.h"
#include "Command_Hub.h"
#include "Menus_And_Add_ons.h"

using namespace std;

class Installation
{
    public:

        static void Ensure_Git_Installation()
        {
            if(!CMD::Is_Git_Installed())
            {
                cout << "\nGit is not installed on your system. Installing Git using winget...\n\n";

                if(!CMD::Install_Git_Via_Winget())
                {
                    cout << "\nGit has been successfully installed.\nPlease restart the Git-Buddy to continue.\n";
                    CMD::Pause();
                }
                else
                {
                    cout << "\nFailed to install Git. Please install it manually from https://git-scm.com\n";
                    CMD::Pause();
                    exit(1);
                }
            }
        }
};

class Configuration
{
    public:
        
        static void Get_GitHub_Credentials(vector<string>& Github_Credentials, string Choice, bool Loop)
        {
            while(Loop)
            {
                cout << "Enter your GitHub username: ";
                getline(cin, Github_Credentials[0]);

                cout << "Enter your GitHub E-mail: ";
                getline(cin, Github_Credentials[1]);

                cout << "Enter the name of your GitHub Repository: ";
                getline(cin, Github_Credentials[2]);

                cout << "Enter your GitHub classic token(Type NONE or none): ";
                getline(cin, Github_Credentials[3]);

                while(Loop)
                {
                    cout << "\nDo you wanna re-enter github credenials(Y/N): ";
                    getline(cin, Choice);

                    if(Choice == "Y" || Choice == "y")
                    {
                        break;
                    }
                    else if(Choice == "N" || Choice == "n")
                    {
                        Loop = false;
                    }
                    else
                    {
                        Add_ons::Margin();
                        Add_ons::Invalid();
                        Add_ons::Margin();
                    }
                }

                Add_ons::Margin();
            }
        }

        static void Configure_Github(vector<string> Github_Credentials)
        {
            if(!CMD::Check_Network_Connection())
            {
                Git::Initialize();
                Git::Branch_Default();
                Git::Configure_Username(Github_Credentials[0]);
                Git::Configure_Email(Github_Credentials[1]);
                Git::Configure_Repository(Github_Credentials[0], Github_Credentials[2], Github_Credentials[3]);

                CMD::Exclude_GBLocal_Files();

                if(!CMD::Is_Repository_Valid(Github_Credentials[0], Github_Credentials[2]))
                {
                    // THE TOTAL FIX: Dynamically detect the default branch from the server
                    // 1. Fetch remote info
                    system("git fetch origin --quiet");
                    // 2. Set the local 'origin/HEAD' to match the server's default branch
                    system("git remote set-head origin -a > nul 2>&1");
                    // 3. Pull from that detected branch
                    Git::Pull("main");

                    Add_ons::Margin();
                    Add_ons::Repository_Initialized();
                }
                else
                {
                    Add_ons::Margin();
                    Add_ons::No_Respsitory_Initialized();
                    
                    CMD::Remove_Git_Config_Folder();
                }
            }
            else
            {
                Add_ons::Margin();
                Add_ons::Network_Not_Found();
                Add_ons::Margin();
            }
        }
};