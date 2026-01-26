#include "Utilities/Menus.h"
#include "Utilities/GitHub-Configuration.h"
#include "Utilities/Add-on.h"
#include "Utilities/Git-Installer.h"
#include "Utilities/Settings.h"

#include "Git-Auto-Sync/Automation.h"

int main()
{
    vector<int> Setting(3, -1);
    string Choice;

    Git_Installer::Ensure_Git_Installation();

    
    while (1)
    {
        Settings::Create_Default_OR_Update_Current_System_Variables(Setting);

        if(Setting[0] == 1 && Setting[2] == 1)
        {
            Automate::Sync(Setting[1], Setting);
        }
        else if (Setting[0] == 1)
        {
            Automate::Push(Setting[1], Setting);
        }
        else if (Setting[2] == 1)
        {
            Automate::Pull(Setting);
        }

        Menus::Main_Menu(Choice);

        Add_on::Margin();

        if (Choice == "1")
        {
            while (1)
            {
                Menus::Push_Menu(Choice);

                Add_on::Margin();

                if (Choice == "1")
                {
                    Automate::Push(Setting[1], Setting);
                    break;
                }
                else if (Choice == "2")
                {
                    Menus::Time_Duration(Choice, Setting);
                    Automate::Push(Setting[1], Setting);

                    break;
                }
                else if (Choice == "3")
                {
                    break;
                }
                else
                {
                    Add_on::Invalid();
                    Add_on::Margin();
                }
            }
        }
        else if (Choice == "2")
        {
            Automate::Pull(Setting);
        }
        else if (Choice == "3")
        {
            Github_Configuration::Configure_Github(
                Github_Configuration::Take_GitHub_Credentials());
        }
        else if (Choice == "4")
        {
            while (1)
            {
                Menus::View_Settings(Setting, Choice);

                Add_on::Margin();

                if (Choice == "Y" || Choice == "y")
                {
                    while (1)
                    {
                        Menus::Edit_Settings(Choice);

                        Add_on::Margin();

                        if (Choice == "1")
                        {

                            while (1)
                            {
                                Menus::Push_Menu(Choice);

                                Add_on::Margin();

                                if (Choice == "1")
                                {
                                    Setting[0] = 1;
                                }
                                else if (Choice == "2")
                                {
                                    Menus::Time_Duration(Choice, Setting);

                                    Add_on::Margin();
                                }
                                else if (Choice == "3")
                                {
                                    break;
                                }
                                else
                                {
                                    Add_on::Invalid();
                                    Add_on::Margin();
                                }
                            }
                        }
                        else if (Choice == "2")
                        {
                            Setting[2] = 1;
                        }
                        else if (Choice == "3")
                        {
                            Setting[0] = 0;
                        }
                        else if (Choice == "4")
                        {
                            Setting[2] = 0;
                        }
                        else if (Choice == "5")
                        {
                            break;
                        }
                        else
                        {
                            Add_on::Invalid();
                            Add_on::Margin();
                        }
                    }

                    Settings::Update_Settings_File(Setting);
                }
                else if (Choice == "N" || Choice == "n")
                {
                    break;
                }
                else
                {
                    Add_on::Invalid();
                    Add_on::Margin();
                }
            }
        }
        else if (Choice == "5")
        {
            break;
        }
        else if (Choice == "6")
        {
            break;
        }
        else
        {
            Add_on::Invalid();
            Add_on::Margin();
        }
    }
}