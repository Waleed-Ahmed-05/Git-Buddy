#pragma once

#include "Local_Copy_Generation.h"

class Termination
{
    public:

        static void Terminate_Thread(atomic<bool>& Termination_Status)
        {
            cout << "\n" << Navigator::PAD << "  Press ANY key to stop Git-Buddy Automation\n\n";

            while(Termination_Status) 
            {
                if(_kbhit())
                {
                    _getch();

                    Termination_Status = false;

                    break;
                }
                
                this_thread::sleep_for(chrono::milliseconds(50));
            }
        }
};

class Automation
{
    public:

        static void Time_Based_Sleep_Chunking_Algorithm(int Delay_Duration, int Chunk_Size, atomic<bool>& Termination_Status)
        {
            Chunk_Size = min(30, max(1, (Delay_Duration * 60) / 100));
            int Sleep_Iterations = (Delay_Duration * 60) / Chunk_Size;

            for(int i = 0; i < Sleep_Iterations && Termination_Status; i++)
            {
                this_thread::sleep_for(chrono::seconds(Chunk_Size));
            }
        }

        static void Git_Auto_Sync(vector<string> GitBuddy_Settings, atomic<bool>& Termination_Status, int Chunk_Size, string Branch)
        {
            Git::Get_Git_Branch();
            ifstream Repository_Branch("Branch.txt");
            getline(Repository_Branch, Branch);
            Repository_Branch.close();
            CMD::Remove_File("Branch.txt");

            while(Termination_Status && (GitBuddy_Settings[0] == "1" || GitBuddy_Settings[2] == "1"))
            {
                if(!CMD::Check_Network_Connection())
                {
                    if(GitBuddy_Settings[0] == "1" && GitBuddy_Settings[2] == "1")
                    {
                        Git::Pull("main"); // LP-Gangster: Check this out
                        Git::Add_All();
                        Git::Commit(GitBuddy_Settings[3]);

                        if(GitBuddy_Settings[4] == "1" && GitBuddy_Settings[5] == "0")
                        {
                            Generation::Local_Copy_Generator(GitBuddy_Settings, Branch, Chunk_Size);
                        }

                        Git::Push(Branch);

                        Time_Based_Sleep_Chunking_Algorithm(stoi(GitBuddy_Settings[1]), Chunk_Size, Termination_Status);
                    }
                    else if(GitBuddy_Settings[0] == "1" && GitBuddy_Settings[2] == "0")
                    {
                        Git::Add_All();
                        Git::Commit(GitBuddy_Settings[3]);

                        if(GitBuddy_Settings[4] == "1" && GitBuddy_Settings[5] == "0")
                        {
                            Generation::Local_Copy_Generator(GitBuddy_Settings, Branch, Chunk_Size);
                        }

                        Git::Push(Branch);

                        Time_Based_Sleep_Chunking_Algorithm(stoi(GitBuddy_Settings[1]), Chunk_Size, Termination_Status);
                    }
                    else if(GitBuddy_Settings[2] == "1" && GitBuddy_Settings[0] == "0")
                    {
                        Git::Pull("main"); // LP-Gangster: Check this out

                        for(int i = 0; i < 100 && Termination_Status; i++)
                        {
                            this_thread::sleep_for(chrono::seconds(3));
                        }
                    }

                    Add_ons::Margin();
                }
                else
                {
                    Add_ons::Network_Not_Found();
                    Add_ons::Margin();

                    break;
                }
            }
        }
        
        static void LCG_Thread(vector<string> GitBuddy_Settings, string Stack_Data, int Stack_Count, atomic<bool>& Termination_Status)
        {
            while(Termination_Status)
            {
                Generation::Local_Copy_Generator(GitBuddy_Settings, Stack_Data, Stack_Count);

                Time_Based_Sleep_Chunking_Algorithm(stoi(GitBuddy_Settings[6]), Stack_Count, Termination_Status);
            }
        }
};