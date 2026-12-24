#include "../Header Files/Loader.h"
#include <fstream>
#include <thread>
#include <chrono>

struct Dialogue
{
    string Heading;
    vector<string> Options;
};

vector<Menu> Menus;
vector<Dialogue> Dialogues;

string Load_Dialogues(string File_Name)
{
    string Line;
    bool Heading_Status = false;

    ifstream File(File_Name);

    if(!File)
    {
        return "Unable to load dialogues.";
    }

    Dialogue D;

    while(getline(File, Line))
    {
        if(Line[0] == '-')
        {
            Dialogues.push_back(D);
            Heading_Status = false;
            D.Options.clear();
            continue;
        }
        else if(!Heading_Status)
        {
            D.Heading = Line;
            Heading_Status = true;
            continue;
        }

        D.Options.push_back(Line);
    }

    return "Dialogues loacted and processed.";
}

string Load_Menus(string File_Name)
{
    string Line;
    bool Heading_Status = false, Codex_Status = false;

    ifstream File(File_Name);

    if(!File)
    {
        return Dialogues[0].Options[0];
    }

    Menu M;

    while(getline(File, Line))
    {
        if(Line[0] == '-')
        {
            Menus.push_back(M);
            Codex_Status = false;
            Heading_Status = false;
            M.Options.clear();
            continue;
        }
        else if(!Codex_Status)
        {
            M.Codex = Line;
            Codex_Status = true;
            continue;
        }
        else if(!Heading_Status)
        {
            M.Heading = Line;
            Heading_Status = true;
            continue;
        }

        M.Options.push_back(Line);
    }

    return Dialogues[0].Options[1];
}

void Animator(string Statement, int Duration)
{
    for(int i = 0; i < Statement.length(); i++)
    {
        cout << Statement[i];
        this_thread::sleep_for(chrono::milliseconds(Duration));
    }
}