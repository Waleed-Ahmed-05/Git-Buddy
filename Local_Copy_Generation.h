# pragma once

class Generation
{
    public:

        static void Local_Copy_Generator(vector<string> GitBuddy_Settings, string Stack_Data, int Stack_Count)
        {
            CMD::Check_Generation_Stack(GitBuddy_Settings[7]);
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

            if(Stack_Count == 0)
            {
                CMD::Generate_Copy(GitBuddy_Settings[7], Time_Stamp);
            }
            else if(Stack_Count > 0 && Stack_Count < 5)
            {
                CMD::Generate_Copy(GitBuddy_Settings[7], Time_Stamp);
            }
            else if(Stack_Count == 5)
            {
                CMD::Get_Oldest_Backup_Stack(GitBuddy_Settings[7]);

                ifstream Oldest_Stack("Oldest.txt");
                getline(Oldest_Stack, Stack_Data);
                Oldest_Stack.close();
                CMD::Remove_File("Oldest.txt");

                Stack_Data = Stack_Data.substr(Stack_Data.find(':') + 1);
                
                CMD::Rename_Directory(GitBuddy_Settings[7], Stack_Data, Time_Stamp);
                CMD::Generate_Copy(GitBuddy_Settings[7], Time_Stamp);
            }
        }
};