#pragma once
#include "Utilities/Command_Hub.h"
#include "Utilities/Menus_And_Add_ons.h"
#include "Local_Copy_Generation.h"
#include "Core/AppState.h"
#include "AI_Services/AIIntegrationService.h"

using namespace std;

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

        static void Time_Based_Sleep_Chunking_Algorithm(int Delay_Duration, int Chunk_Size, atomic<bool>& Termination_Status)
        {
            Chunk_Size = min(30, max(1, (Delay_Duration * 60) / 100));
            int Sleep_Iterations = (Delay_Duration * 60) / Chunk_Size;

            for(int i = 0; i < Sleep_Iterations && Termination_Status; i++)
            {
                this_thread::sleep_for(chrono::seconds(Chunk_Size));
            }
        }

        static void Git_Auto_Sync(AppSettings& settings, atomic<bool>& Termination_Status, int Chunk_Size, string Branch)
        {
            while(Termination_Status && (settings.auto_push_enabled || settings.instant_pull_enabled))
            {
                // Refresh branch settings in each iteration to pick up GUI changes
                Branch = (!settings.push_branch.empty() && settings.push_branch != "Select Branch") ? settings.push_branch : "main";
                string PullBranch = !settings.pull_branch.empty() ? settings.pull_branch : "main";

                if(!CMD::Check_Network_Connection())
                {
                    if(settings.auto_push_enabled && settings.instant_pull_enabled)
                    {
                        g_state.LogToConsole("Starting Sync (Pull + Push)...");
                        Git::Pull(PullBranch);
                        g_state.LogToConsole("Pulling from " + PullBranch, "CMD");
                        
                        Git::Add_All();
                        g_state.LogToConsole("Staging all changes", "CMD");

                        // ---- AI COMMIT MESSAGE LOGIC ----
                        string finalMsg = settings.commit_message;
                        if (g_state.ai_initialized && strlen(g_state.ai_api_key) > 0) {
                            g_state.LogToConsole("Requesting AI commit message...");
                            string aiMsg = AIIntegrationService::GenerateCommitMessage(Branch);
                            if (!aiMsg.empty() && aiMsg.find("[ERROR]") == string::npos) {
                                finalMsg = aiMsg;
                                g_state.LogToConsole("AI Message: " + finalMsg);
                            }
                        }
                        Git::Commit(finalMsg);
                        g_state.LogToConsole("Committed changes", "CMD");

                        if(settings.lcg_with_push && !settings.lcg_enabled)
                        {
                            g_state.LogToConsole("Creating local backup snapshot...");
                            Generation::Local_Copy_Generator(settings, Branch, Chunk_Size);
                        }

                        Git::Push(Branch);
                        g_state.LogToConsole("Pushing to origin " + Branch, "CMD");

                        g_state.LogToConsole("Sync Complete. Sleeping for " + to_string(settings.auto_push_delay) + "m");
                        Time_Based_Sleep_Chunking_Algorithm(settings.auto_push_delay, Chunk_Size, Termination_Status);
                    }
                    else if(settings.auto_push_enabled && !settings.instant_pull_enabled)
                    {
                        g_state.LogToConsole("Starting Auto-Push...");
                        Git::Add_All();
                        g_state.LogToConsole("Staging all changes", "CMD");

                        // ---- AI COMMIT MESSAGE LOGIC ----
                        string finalMsg = settings.commit_message;
                        if (g_state.ai_initialized && strlen(g_state.ai_api_key) > 0) {
                            g_state.LogToConsole("Requesting AI commit message...");
                            string aiMsg = AIIntegrationService::GenerateCommitMessage(Branch);
                            if (!aiMsg.empty() && aiMsg.find("[ERROR]") == string::npos) {
                                finalMsg = aiMsg;
                                g_state.LogToConsole("AI Message: " + finalMsg);
                            }
                        }
                        Git::Commit(finalMsg);
                        g_state.LogToConsole("Committed changes", "CMD");

                        if(settings.lcg_with_push && !settings.lcg_enabled)
                        {
                            g_state.LogToConsole("Creating local backup snapshot...");
                            Generation::Local_Copy_Generator(settings, Branch, Chunk_Size);
                        }

                        Git::Push(Branch);
                        g_state.LogToConsole("Pushing to origin " + Branch, "CMD");

                        g_state.LogToConsole("Push Complete. Sleeping for " + to_string(settings.auto_push_delay) + "m");
                        Time_Based_Sleep_Chunking_Algorithm(settings.auto_push_delay, Chunk_Size, Termination_Status);
                    }
                    else if(settings.instant_pull_enabled && !settings.auto_push_enabled)
                    {
                        g_state.LogToConsole("Checking for updates (Instant-Pull)...");
                        Git::Pull(PullBranch);
                        g_state.LogToConsole("Pulling from " + PullBranch, "CMD");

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
        
        static void LCG_Thread(AppSettings& settings, string Stack_Data, int Stack_Count, atomic<bool>& Termination_Status)
        {
            while(Termination_Status)
            {
                Generation::Local_Copy_Generator(settings, Stack_Data, Stack_Count);

                Time_Based_Sleep_Chunking_Algorithm(settings.lcg_delay, Stack_Count, Termination_Status);
            }
        }
};