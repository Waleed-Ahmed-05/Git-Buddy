#include "Loader.h"

int main()
{
    Animator(Load_Menus("Menus.txt"), 50);

    for(int i = 0; i < Menus.size(); i++)
    {
        Animator(Menus[i].Heading, 50);

        for(int j = 0; j < Menus[i].Options.size(); j++)
        {
            Animator(Menus[i].Options[j], 50);
        }
    }
}