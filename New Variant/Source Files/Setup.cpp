#include "../Header Files/Setup.h"

struct GitHub_Credentials
{
    string Email, Username, Repository, Token;
};

void Configure_Github(vector<Menu> Menus)
{
    GitHub_Credentials GC;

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
    }
}