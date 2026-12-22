#pragma once

#include <iostream>
#include <vector>
using namespace std;

struct Menu
{
    string Codex;
    string Heading;
    vector<string> Options;
};

extern vector<Menu> Menus;

string Load_Menus(string File_Name);
string Load_Dialogues(string File_Name);

void Animator(string Statement, int Duration);