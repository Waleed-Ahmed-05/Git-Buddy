#pragma once

#include "Libraries.h"

class Menus
{   
    public:

        static void Main_Menu(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n";
            cout << "1. Setup Auto-Push\n";
            cout << "2. Setup Auto-Pull\n";
            cout << "3. Setup Github\n";
            cout << "4. Settings\n";
            cout << "5. Exit\n\n";
            cout << "Enter your choice: ";
            cin >> Choice;
        }

        static void View_Settings(vector<int> Setting, string& Choice)
        {
            cout << "\nCurrent Settings:\n\n";
            cout << "Auto Push Enabled: "; Display_Status(Setting[0]);
            cout << "\nAuto Push Delay Time: " << Setting[1] << " min";
            cout << "\nInstant Pull Enabled: "; Display_Status(Setting[2]);
            cout << "\n\nDo you wanna change the current settings(Y/N): ";
            cin >> Choice;
        }

        static void Display_Status(int Status)
        {
            if(Status)
            {
                cout << "True";
            }
            else
            {
                cout << "False";
            }
        }

        static void Edit_Settings(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n";
            cout << "1. Enable Auto Push\n";
            cout << "2. Enable Instant Pull\n";
            cout << "3. Disable Auto Push\n";
            cout << "4. Disable Instant Pull\n";
            cout << "5. Go Back\n\n";
            cout << "Enter your choice: ";
            cin >> Choice;
        }

        static void Push_Menu(string& Choice)
        {
            cout << "\nWhat do you wanna do?\n\n";
            cout << "1. Go With Default Time Duration\n";
            cout << "2. Go With A New Time Duration\n";
            cout << "3. Go Back\n\n";
            cout << "Enter your choice: ";
            cin >> Choice;
        }

        static void Time_Duration(string Choice, vector<int>& Setting)
        {
            cout << "\nEnter Delay Duration For Auto Push : ";
            cin >> Choice;

            Setting[0] = 1;
            Setting[1] = stoi(Choice);
        }
};