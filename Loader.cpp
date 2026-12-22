#include "Loader.h"
#include <fstream>
#include <thread>
#include <chrono>

using namespace chrono_literals;

vector<Menu> Menus;

string Load_Menus(string File_Name)
{
    string Line;
    bool Status = false;

    ifstream file(File_Name);

    if(!file)
    {
        return "Unable to load menus.\n";
    }

    Menu M;

    while(getline(file, Line))
    {
        if(Line[0] == '-')
        {
            Menus.push_back(M);
            Status = false;
            continue;
        }
        else if(!Status)
        {
            M.Heading = Line;
            Status = true;
            continue;
        }

        M.Options.push_back(Line);
    }

    return "Menus loacted and processed.\n";
}

void Animator(string Statement, int Duration)
{
    for(int i = 0; i < Statement.length(); i++)
    {
        cout << Statement[i];
        this_thread::sleep_for(chrono::milliseconds(Duration));
    }
}