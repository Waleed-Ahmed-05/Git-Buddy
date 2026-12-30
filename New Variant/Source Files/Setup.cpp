#include "../Header Files/Setup.h"

void Provide_GitHub_Credentials(vector<Menu> Menus)
{
    GitHub_Credentials GC;
    string Confirmation;

    while(true)
    {
        Animator(Menus[1].Options[0], 50);
        getline(cin, GC.Email);
        Animator(Menus[1].Options[1], 50);
        getline(cin, GC.Username);
        Animator(Menus[1].Options[2], 50);
        getline(cin, GC.Repository);
        Animator(Menus[1].Options[3], 50);
        getline(cin, GC.Token);
        Animator(Menus[2].Options[0], 50);
        getline(cin, Confirmation);

        if(Confirmation == "Yes" || Confirmation == "YES" || Confirmation == "yes" || Confirmation == "y")
        {
            continue;
        }
        else if(Confirmation == "No" || Confirmation == "NO" || Confirmation == "no" || Confirmation == "n")
        {
            break;
        }
        else
        {
            Animator(Dialogues[1].Options[0], 50);
        }
    }
}