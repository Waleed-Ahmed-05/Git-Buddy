#include "Header Files/Loader.h"
#include "Header Files/Setup.h"
#include "Header Files/Command-Hub.h"

int Load_UI(int Menu_Number, string Mode, int Animation_Time)
{
    int Choice = 0;

    while(true)
    {
        Clear_Screen();

        if(Mode == "NO_ANIM")
        {
            cout << Menus[Menu_Number].Heading;
        }
        else if(Mode == "WITH_ANIM")
        {
            Animator(Menus[Menu_Number].Heading, Animation_Time);
        }
        
        cout << endl << endl;

        for(int i = 0; i < Menus[Menu_Number].Options.size(); i++)
        {
            if(i == Choice)
            {
                cout << " > ";
            }
            else
            {
                cout << "   ";
            }

            if(Mode == "NO_ANIM")
            {
                cout << Menus[Menu_Number].Options[i];
            }
            else if(Mode == "WITH_ANIM")
            {
                Animator(Menus[Menu_Number].Options[i], Animation_Time);
            }

            cout << endl;
        }

        Mode = "NO_ANIM";
        int Input_Key = _getch();

        if(Input_Key == 0 || Input_Key == 224)
        {
            Input_Key = _getch();

            if(Input_Key == 72 && Choice > 0)
            {
                Choice = Choice - 1;
            }
            else if(Input_Key == 80 && Choice < Menus[Menu_Number].Options.size())
            {
                Choice = Choice + 1;
            }
        }
        else if(Input_Key == 13)
        {
            return Choice;
        }
    }
}

int main()
{
    Animator(Load_Dialogues("Text Files/Dialogues.txt"), 50);
    cout << "\n";
    Animator(Load_Menus("Text Files/Menus.txt"), 50);
    cout << "\n";

    // for(int i = 0; i < Menus.size(); i++)
    // {
    //     cout << "Heading: ";
    //     Animator(Menus[i].Heading, 50);
    //     cout << "\n";

    //     for(int j = 0; j < Menus[i].Options.size(); j++)
    //     {
    //         cout << "Option" << j + 1 << ": ";
    //         Animator(Menus[i].Options[j], 50);
    //         cout << "\n";
    //     }
    // }
    
    // Provide_GitHub_Credentials(Menus);

    cout << Load_UI(0, "WITH_ANIM", 50);
}