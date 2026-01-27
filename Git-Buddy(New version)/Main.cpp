#include "Utilities/Menus_And_Add_ons.h"
#include "Utilities/Git_Configuration.h"
#include "Utilities/Settings.h"

int main()
{
    string Choice;

    vector<string> Github_Credentials(4);
    vector<string> Settings(3);

    bool Loop = true;

    Settings::Create_GitIgnore_File();
    Settings::Create_Settings_File();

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
            break;
        }
        else
        {
            Add_ons::Invalid();
        }

        Add_ons::Margin();
    }
}