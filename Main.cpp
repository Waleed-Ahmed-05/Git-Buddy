#include "Utilities/Menus.h"
#include "Utilities/GitHub-Configration.h"
#include "Utilities/Add-on.h"
#include "Utilities/Git-Installer.h"

using namespace std;
int main()
{
    Git_Installer::Ensure_Git_Installation();
    
    string Choice;

    while(true)
    {
        Menus::Main_Menu();
        cin >> Choice;

        if(Choice == "1")
        {
            Github_Configuration::Configure_Github
            (
                Github_Configuration::Take_GitHub_Credentials()
            );
        }
        else if (Choice == "2")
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