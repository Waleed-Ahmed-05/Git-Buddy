# pragma once

#include "Libraries.h"
#include "Menus_And_Add_ons.h"
#include "Command_Hub.h"

class Configuration
{
    public:
        
        static void Get_GitHub_Credentials(vector<string>& Github_Credentials, string Choice, bool Loop)
        {
            while(Loop)
            {
                cout << "Enter your GitHub username: ";
                cin >> Github_Credentials[0];

                cout << "Enter your GitHub E-mail: ";
                cin >> Github_Credentials[1];

                cout << "Enter the name of your GitHub Repository: ";
                cin >> Github_Credentials[2];

                cout << "Enter your GitHub classic token(Type NONE or none): ";
                cin >> Github_Credentials[3];

                while(1)
                {
                    cout << "\nDo you wanna re-enter github credenials(Y/N): ";
                    cin >> Choice;

                    if(Choice == "Y" || Choice == "y")
                    {
                        break;
                    }
                    else if(Choice == "N" || Choice == "n")
                    {
                        Loop = false;
                        break;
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
            Git::Initialize();
            Git::Branch_Default();
            Git::Configure_Username(Github_Credentials[0]);
            Git::Configure_Email(Github_Credentials[1]);
            Git::Configure_Repository(Github_Credentials[0], Github_Credentials[2], Github_Credentials[3]);
            Git::Pull("main");
            Git::Add_All();
            Git::Commit("Pushed via Git-Buddy");
            Git::Push("main");
        }
};