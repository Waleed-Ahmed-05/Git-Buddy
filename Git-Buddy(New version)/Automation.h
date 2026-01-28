#pragma once

class Automation
{
    public:

        static void Git_Auto_Sync(vector<string> GitBuddy_Settings)
        {
            while(1 && (stoi(GitBuddy_Settings[0]) || stoi(GitBuddy_Settings[2])))
            {
                if(stoi(GitBuddy_Settings[0]) && stoi(GitBuddy_Settings[2]))
                {
                    // Figure ths one out once this starts working. How will it switch branhces automatically?
                    Git::Pull("main");
                    Git::Add_All();
                    Git::Commit(GitBuddy_Settings[3]);
                    // Figure ths one out once this starts working. How will it switch branhces automatically?
                    Git::Push("main");

                    this_thread::sleep_for(chrono::minutes(stoi(GitBuddy_Settings[1])));                    
                }
                else if(stoi(GitBuddy_Settings[0]) && !stoi(GitBuddy_Settings[2]))
                {
                    Git::Add_All();
                    Git::Commit(GitBuddy_Settings[3]);
                    // Figure ths one out once this starts working. How will it switch branhces automatically?
                    Git::Push("main");

                    this_thread::sleep_for(chrono::minutes(stoi(GitBuddy_Settings[1])));
                }
                else if(stoi(GitBuddy_Settings[2]) && !stoi(GitBuddy_Settings[0]))
                {
                    // Figure ths one out once this starts working. How will it switch branhces automatically?
                    Git::Pull("main");
                    
                    this_thread::sleep_for(chrono::minutes(5));
                }

                Add_ons::Margin();
            }
        }
};