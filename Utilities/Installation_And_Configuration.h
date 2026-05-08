# pragma once

class Installation
{
    public:

        static void Ensure_Git_Installation()
        {
            if(!CMD::Is_Git_Installed())
            {
                cout << "\n" << Navigator::PAD << "Git is not installed on your system. Installing Git using winget...\n\n";

                if(!CMD::Install_Git_Via_Winget())
                {
                    cout << "\n" << Navigator::PAD << "Git has been successfully installed.\n" << Navigator::PAD << "Please restart the Git-Buddy to continue.\n";
                    CMD::Pause();
                }
                else
                {
                    cout << "\n" << Navigator::PAD << "Failed to install Git. Please install it manually from https://git-scm.com\n";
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
                cout << Navigator::PAD << "  Enter your GitHub username: ";
                getline(cin, Github_Credentials[0]);

                cout << Navigator::PAD << "  Enter your GitHub E-mail: ";
                getline(cin, Github_Credentials[1]);

                cout << Navigator::PAD << "  Enter the name of your GitHub Repository: ";
                getline(cin, Github_Credentials[2]);

                cout << Navigator::PAD << "  Enter your GitHub classic token(Type NONE or none): ";
                getline(cin, Github_Credentials[3]);

                while(Loop)
                {
                    cout << "\n" << Navigator::PAD << "  Do you wanna re-enter github credenials(Y/N): ";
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
                        Add_ons::Invalid();
                        Navigator::Pause();
                    }
                }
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
                    Git::Pull("main");

                    Add_ons::Repository_Initialized();
                    Navigator::Pause();
                }
                else
                {
                    Add_ons::No_Respsitory_Initialized();
                    Navigator::Pause();
                    
                    CMD::Remove_Git_Config_Folder();
                }
            }
            else
            {
                Add_ons::Network_Not_Found();
                Navigator::Pause();
            }
        }
};