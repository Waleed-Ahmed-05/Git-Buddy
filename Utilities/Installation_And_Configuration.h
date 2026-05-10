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
                    cout << "\n  Git has been successfully installed.\n" << "  Please restart the Git-Buddy to continue.\n";
                }
                else
                {
                    cout << "\n  Failed to install Git. Please install it manually from https://git-scm.com\n";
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
                string user  = Github_Credentials[0];
                string email = Github_Credentials[1];
                string repo  = Github_Credentials[2];
                string token = Github_Credentials[3];

                // 1. Validate remote repository first (now includes Token for private repos)
                if(CMD::Is_Repository_Valid(user, repo, token))
                {
                    Git::Initialize();
                    Git::Branch_Default();
                    Git::Configure_Username(user);
                    Git::Configure_Email(email);
                    Git::Configure_Repository(user, repo, token);

                    CMD::Exclude_GBLocal_Files();

                    // Try to pull default branch
                    Git::Pull("main"); 

                    Add_ons::Margin();
                    Add_ons::Repository_Initialized();
                }
                else
                {
                    Add_ons::Margin();
                    Add_ons::No_Respsitory_Initialized();
                    cout << "\n  [ERROR] Could not validate repository: " << user << "/" << repo << "\n";
                    cout << "  [ERROR] Please check your username, repository name, and Token (if private).\n";
                }
            }
            else
            {
                Add_ons::Network_Not_Found();
            }
        }
        
};