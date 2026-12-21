# pragma once

class Sparsing
{
    public:

        static void Configure_Data_Sparser(vector<string>& Github_Credentials, string Choice, bool Loop)
        {
            while(Loop)
            {
                cout << Navigator::PAD << "  Enter Repository's Name: ";
                getline(cin, Github_Credentials[0]);

                cout << Navigator::PAD << "  Provide Repository's Owner Username: ";
                getline(cin, Github_Credentials[1]);

                cout << Navigator::PAD << "  Provide a directory for checkout: ";
                getline(cin, Github_Credentials[2]);

                cout << Navigator::PAD << "  Enter which file(with extension)/folder(name only) to extact: ";
                getline(cin, Github_Credentials[3]);

                cout << Navigator::PAD << "  Enter branch name: ";
                getline(cin, Github_Credentials[4]);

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
                        Add_ons::Margin();
                        Add_ons::Invalid();
                        Add_ons::Margin();
                    }
                }

                Add_ons::Margin();
            }
        }

        static void Initialize_Data_Sparser(vector<string> Github_Credentials)
        {
            if(!CMD::Check_Network_Connection())
            {
                if(!CMD::Is_Repository_Valid(Github_Credentials[1], Github_Credentials[0]))
                {
                    if(!CMD::Is_PWD_Valid(Github_Credentials[2]))
                    {
                        Git::Clone_Branch_History(Github_Credentials[1], Github_Credentials[0]);
                        Git::Initiate_Checkout(Github_Credentials[0], Github_Credentials[3], Github_Credentials[4]);
                        CMD::Finish_Checkout(Github_Credentials[0]);
                        CMD::Move_Checkout(Github_Credentials[0], Github_Credentials[2]);
                    }
                    else
                    {
                        Add_ons::Margin();
                        Add_ons::Invalid_PWD();
                        Add_ons::Margin();
                    }                    
                }
                else
                {
                    Add_ons::Margin();
                    Add_ons::No_Repository_Found();
                    Add_ons::Margin();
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