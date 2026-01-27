#include "Utilities/Menus_And_Add_ons.h"
#include "Utilities/Git_Configuration.h"

int main()
{
    string Choice;
    vector<string> Github_Credentials(4);
    bool Loop = true;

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