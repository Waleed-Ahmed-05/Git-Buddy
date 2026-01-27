#pragma once

#include "../Utilities/Libraries.h"
#include "../Utilities/Settings.h"
#include "../Utilities/Networking.h"
#include "../Utilities/Command-Hub.h"
#include "../Utilities/Add-on.h"

class Automate
{
    private:

        static bool Validate(vector<int>& Setting, int Push_Index, int Pull_Index = -1)
        {
            if(!Git::Is_Git_Initialized())
            {
                return false;
            }

            if(Pull_Index == -1)
            {
                return (Setting[Push_Index] == 1);
            }

            return (Setting[Push_Index] == 1 && Setting[Pull_Index] == 1);
        }

        static void Execute_Push()
        {
            Git::Add_All();
            Git::Commit();
            Git::Push();
        }

        static void Execute_Pull()
        {
            Git::Pull();
        }

        static void Execute_Sync()
        {
            Git::Pull();
            Git::Add_All();
            Git::Commit();
            Git::Push();
        }

        static void Process_With_Delay(int Delay_Minutes, vector<int>& Setting, void (*Execute)(), bool (*Validate_Func)(vector<int>&), const string& Action_Name, const string& Validation_Error)
        {
            while(1)
            {
                if(!Network::Ping_Network_Connection())
                {
                    cout << "\nNetwork connection failed. Retrying in 5 seconds...\n";
                    this_thread::sleep_for(chrono::seconds(5));
                    continue;
                }

                if(!Validate_Func(Setting))
                {
                    cout << "\n" << Validation_Error << "\n";
                    Add_on::Margin();
                    break;
                }

                cout << "\n" << Action_Name << "...\n";
                Execute();
                cout << "\n" << Action_Name << " completed successfully!\n";
                cout << "Next " << Action_Name << " scheduled after " << Delay_Minutes << " minute(s).\n";
                Add_on::Margin();

                this_thread::sleep_for(chrono::minutes(Delay_Minutes));
            }
        }

        static bool Validate_Push_Wrapper(vector<int>& Setting)
        {
            return Validate(Setting, 0);
        }

        static bool Validate_Pull_Wrapper(vector<int>& Setting)
        {
            return Validate(Setting, 2);
        }

        static bool Validate_Sync_Wrapper(vector<int>& Setting)
        {
            return Validate(Setting, 0, 2);
        }

    public:

        static void Start_Process(int Delay, vector<int>& Setting, void (*Execute)(), bool (*Validate_Func)(vector<int>&), const string& Process_Name, const string& Validation_Error)
        {
            if(!Network::Ping_Network_Connection())
            {
                cout << "\nNo network connection. Please enable network and try again.\n";
                Add_on::Margin();
                return;
            }

            if(!Validate_Func(Setting))
            {
                cout << "\n" << Validation_Error << "\n";
                Add_on::Margin();
                return;
            }

            cout << "\nStarting " << Process_Name << " with duration (" << Delay << " minute(s))...\n";
            Add_on::Margin();
            
            Process_With_Delay(Delay, Setting, Execute, Validate_Func, Process_Name, Validation_Error);
        }

        static void Push(int Delay, vector<int>& Setting)
        {
            Start_Process(Delay, Setting, Execute_Push, Validate_Push_Wrapper, "auto-push", "Validation failed. Ensure Git is initialized and auto-push is enabled in settings.");
        }

        static void Pull(vector<int>& Setting)
        {
            Start_Process(5, Setting, Execute_Pull, Validate_Pull_Wrapper, "auto-pull", "Validation failed. Ensure Git is initialized and instant pull is enabled in settings.");
        }

        static void Sync(int Delay, vector<int>& Setting)
        {
            Start_Process(Delay, Setting, Execute_Sync, Validate_Sync_Wrapper, "auto-sync", "Validation failed. Ensure Git is initialized and both auto-push and instant pull are enabled in settings.");
        }
};