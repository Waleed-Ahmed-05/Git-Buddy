#include "Header Files/Loader.h"
#include "Header Files/Setup.h"

int main()
{
    Animator(Load_Dialogues("Text Files/Dialogues.txt"), 50);
    cout << "\n";
    Animator(Load_Menus("Text Files/Menus.txt"), 50);
    cout << "\n";

    for(int i = 0; i < Menus.size(); i++)
    {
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
    
    Provide_GitHub_Credentials(Menus);
}