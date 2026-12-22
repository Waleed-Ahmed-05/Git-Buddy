#include "Loader.h"

int main()
{
    Animator(Load_Dialogues("Dialogues.txt"), 50);
    cout << "\n";
    Animator(Load_Menus("Menus.txt"), 50);
    cout << "\n";

    for(int i = 0; i < Menus.size(); i++)
    {
        cout << "Code: "<< Menus[i].Codex << "\n";
        cout << "Heading: ";
        Animator(Menus[i].Heading, 50);
        cout << "\n";

        for(int j = 0; j < Menus[i].Options.size(); j++)
        {
            cout << "Option" << j + 1 << ": ";
            Animator(Menus[i].Options[j], 50);
            cout << "\n";
        }
    }
}