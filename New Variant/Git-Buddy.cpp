#include "Header Files/Loader.h"
#include "Header Files/Setup.h"
#include "Header Files/Command-Hub.h"

void Data_Loader(string Dialogues_Path, string Menus_Path)
{
    Animator(Load_Dialogues(Dialogues_Path), 50);
    cout << endl;
    Animator(Load_Menus(Menus_Path), 50);
    cout << endl;
}

int Load_UI(vector<Menu> Menus, int Menu_Number, bool Animation_Mode, int Animation_Time)
{
    int Choice = 0;

    while(true)
    {
        Clear_Screen();

        if(Animation_Mode == true)
        {
            Animator(Menus[Menu_Number].Heading, Animation_Time);
        }
        else
        {
            cout << Menus[Menu_Number].Heading;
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

            cout << i + 1 << ". ";

            if(Animation_Mode == true)
            {
                Animator(Menus[Menu_Number].Options[i], Animation_Time);
            }
            else
            {
                cout << Menus[Menu_Number].Options[i];
            }

            cout << endl;
        }

        Animation_Mode = false;
        int Input_Key = _getch();

        if(Input_Key == 0 || Input_Key == 224)
        {
            Input_Key = _getch();

            if(Input_Key == 72 && Choice > 0)
            {
                Choice--;
            }
            else if(Input_Key == 80 && Choice < Menus[Menu_Number].Options.size() - 1)
            {
                Choice++;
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
    Data_Loader("Text Files/Dialogues.txt", 
                "Text Files/Menus.txt");

    while(true)
    {
        string Choice = Menus[0].Options[Load_UI(Menus, 0, true, 50)];
        
        if(Choice == "Configure GitHub")
        {
            Provide_GitHub_Credentials(Menus);
        }
        else if(Choice == "Exit")
        {
            break;
        }
        else
        {
            cout << endl;
            Animator(Menus[0].Heading, 50);
            Animator(" does contain the selected definition at the moment.", 50);
            _getch();
        }
    }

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
}