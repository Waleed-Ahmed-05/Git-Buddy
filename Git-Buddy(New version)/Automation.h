#pragma once

class Termination
{
    public:

        static void Terminate_Thread(atomic<bool>& Termination_Status)
        {
            cout << "Press ANY key to stop Git-Buddy Automation\n\n";
            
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

        static void Git_Auto_Sync(vector<string> GitBuddy_Settings, atomic<bool>& Termination_Status, int Chunk_Size, string Branch)
        {
            Git::Get_Git_Branch();

            ifstream Repository_Branch("Branch.txt");

            getline(Repository_Branch, Branch);

            Repository_Branch.close();

            CMD::Remove_File("Branch.txt");

            while(Termination_Status && (stoi(GitBuddy_Settings[0]) || stoi(GitBuddy_Settings[2])))
            {
                if(!CMD::Check_Network_Connection())
                {
                    if(stoi(GitBuddy_Settings[0]) && stoi(GitBuddy_Settings[2]))
                    {
                        Git::Pull(Branch);
                        Git::Add_All();
                        Git::Commit(GitBuddy_Settings[3]);
                        Git::Push(Branch);

                        Chunk_Size = min(30, max(1, (stoi(GitBuddy_Settings[1]) * 60) / 100));

                        for(int i = 0; i < ((stoi(GitBuddy_Settings[1]) * 60) / Chunk_Size) && Termination_Status; i++)
                        {
                            this_thread::sleep_for(chrono::seconds(Chunk_Size));
                        }
                    }
                    else if(stoi(GitBuddy_Settings[0]) && !stoi(GitBuddy_Settings[2]))
                    {
                        Git::Add_All();
                        Git::Commit(GitBuddy_Settings[3]);
                        Git::Push(Branch);
                        
                        Chunk_Size = min(30, max(1, (stoi(GitBuddy_Settings[1]) * 60) / 100));

                        for(int i = 0; i < ((stoi(GitBuddy_Settings[1]) * 60) / Chunk_Size) && Termination_Status; i++)
                        {
                            this_thread::sleep_for(chrono::seconds(Chunk_Size));
                        }
                    }
                    else if(stoi(GitBuddy_Settings[2]) && !stoi(GitBuddy_Settings[0]))
                    {
                        Git::Pull(Branch);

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
};