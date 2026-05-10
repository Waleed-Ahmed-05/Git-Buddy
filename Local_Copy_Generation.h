#pragma once
#include "Utilities/Libraries.h"
#include "Utilities/Command_Hub.h"
#include "Core/AppState.h"

using namespace std;

class Generation
{
    public:

        static void Local_Copy_Generator(const AppSettings& settings, string Stack_Data, int Stack_Count)
        {
            CMD::Check_Generation_Stack(settings.lcg_path);
            ifstream PWD("Count.txt");
            getline(PWD, Stack_Data);
            PWD.close();
            CMD::Remove_File("Count.txt");

            Stack_Count = stoi(Stack_Data);

            time_t now = time(nullptr);
            tm Local_Time;
            localtime_s(&Local_Time, &now);
            char Time_Stamp[30];
            strftime(Time_Stamp, sizeof(Time_Stamp), "Date_%Y_%m_%d_Time_%H_%M_%S", &Local_Time);

            if(Stack_Count >= 0 && Stack_Count < 5)
            {
                CMD::Generate_Copy(settings.lcg_path, Time_Stamp);
            }
            else if(Stack_Count == 5)
            {
                CMD::Get_Oldest_Backup_Stack(settings.lcg_path);

                ifstream Oldest_Stack("Oldest.txt");
                getline(Oldest_Stack, Stack_Data);
                Oldest_Stack.close();
                CMD::Remove_File("Oldest.txt");

                Stack_Data = Stack_Data.substr(Stack_Data.find(':') + 1);
                
                CMD::Rename_Directory(settings.lcg_path, Stack_Data, Time_Stamp);
                CMD::Generate_Copy(settings.lcg_path, Time_Stamp);
            }
        }
};