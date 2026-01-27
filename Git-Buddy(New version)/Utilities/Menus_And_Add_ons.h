# pragma once

#include "Libraries.h"

class Menus
{
    public:

        static void Main_Menu(string& Choice)
        {
            cout << "What do you wanna do?\n\n"
                    "1. Configure Github\n"
                    "2. Exit\n\n"
                    "Enter your choice: ";
            
            cin >> Choice;
        }
};

class Add_ons
{
    public:

        static void Invalid()
        {
            cout << "! ! ! INVALID INPUT ! ! !";
        }

        static void Margin()
        {
            cout << "\n-------------------------------------------------------------\n";
        }
};