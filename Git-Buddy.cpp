#include "Loader.h"

int main()
{
    cout << Load_Menus("Menus.txt");

    for(int i = 0; i < Menus.size(); i++)
    {
        cout << Menus[i].Heading << "\n";

        for(int j = 0; j < Menus[i].Options.size(); j++)
        {
            cout << Menus[i].Options[j] << "\n";
        }
    }
}