#include "Utilities/Menus_And_Add_ons.h"
#include "Utilities/Git_Configuration.h"
#include "Utilities/Settings.h"

int main()
{
    string Choice;

    int Counter;

    bool Loop = true;

    vector<string> Github_Credentials(4);
    vector<string> GitBuddy_Settings(3);

    Settings::Create_GitIgnore_File();
    Settings::Create_Settings_File(GitBuddy_Settings, Loop);

    if(Loop)
    {
        Settings::Read_Settings_File(GitBuddy_Settings, Choice, Counter);
    }

    while(1)
    {
        Menus::Main_Menu(Choice);

        Add_ons::Margin();

        if(Choice == "1")
        {
            Configuration::Get_GitHub_Credentials(Github_Credentials, Choice, Loop);
            Configuration::Configure_Github(Github_Credentials);
        }
        else if(Choice == "2")
        {
            while(1)
            {
                Menus::View_Settings(GitBuddy_Settings, Choice);

                Add_ons::Margin();

                if(Choice == "Y" || Choice == "y")
                {
                    while(1)
                    {
                        Menus::Settings_Menu(Choice);

                        Add_ons::Margin();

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
                            
                            while(1)
                            {
                                Menus::Settings_Menu_01(Choice);
                                
                                Add_ons::Margin();

                                if(Choice == "1")
                                {
                                    break;
                                }
                                else if(Choice == "2")
                                {
                                    if(GitBuddy_Settings[0] == "0")
                                    {
                                        GitBuddy_Settings[0] = "1";
                                    }
                                    else
                                    {
                                        GitBuddy_Settings[0] = "0";
                                    }

                                    Menus::Settings_Sub_Menu_01(Choice);

                                    GitBuddy_Settings[1] = Choice;

                                    break;
                                }
                                else
                                {
                                    Add_ons::Invalid();
                                    Add_ons::Margin();
                                }
                            }

                            break;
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
                            break;
                        }
                        else
                        {
                            Add_ons::Invalid();
                            Add_ons:: Margin();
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
        else if(Choice == "3")
        {
            break;
        }
        else
        {
            Add_ons::Invalid();
            Add_ons::Margin();
        }
    }
}