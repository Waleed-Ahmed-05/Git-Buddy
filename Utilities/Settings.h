# pragma once

class Settings
{
    public:

        static void Create_Settings_File(vector<string>& GitBuddy_Settings, bool& Loop)
        {
            ifstream Reading_Settings_File("GitBuddy_Settings.txt");

            if(!Reading_Settings_File)
            {
                GitBuddy_Settings[0] = "0";
                GitBuddy_Settings[1] = "5";
                GitBuddy_Settings[2] = "0";
                GitBuddy_Settings[3] = "Pushed via Git-Buddy";
                GitBuddy_Settings[4] = "0";
                GitBuddy_Settings[5] = "0";
                GitBuddy_Settings[6] = "30";
                GitBuddy_Settings[7] = "NO PWD DEFINED";
                GitBuddy_Settings[8] = "Select Branch"; // Default local push branch
                GitBuddy_Settings.push_back("main"); // GitBuddy_Settings[9] Default pull branch

                ofstream Writing_To_Settings_File("GitBuddy_Settings.txt");

                Writing_To_Settings_File << "Auto Push Enabled: " << GitBuddy_Settings[0] << "\n"
                                         << "Auto Push Delay: " << GitBuddy_Settings[1] << "\n"
                                         << "Instant Pull Enabled: " << GitBuddy_Settings[2] << "\n"
                                         << "Git Commit Message: " << GitBuddy_Settings[3] << "\n"
                                         << "Local Copy Generation with Push: " << GitBuddy_Settings[4] << "\n"
                                         << "Local Copy Generation Enabled: " << GitBuddy_Settings[5] << "\n"
                                         << "Local Copy Generation Delay: " << GitBuddy_Settings[6] << "\n"
                                         << "Local Copy Generation PWD: " << GitBuddy_Settings[7] << "\n"
                                         << "Push Local Branch: " << GitBuddy_Settings[8] << "\n"
                                         << "Pull Remote Branch: " << GitBuddy_Settings[9] << "\n";

                Writing_To_Settings_File.close();

                CMD::Hide_File("GitBuddy_Settings.txt");

                Loop = false;
            }

            Reading_Settings_File.close();
        }

        static void Read_Settings_File(vector<string>& GitBuddy_Settings,string Extracted_Data, int Counter)
        {
            ifstream Reading_Settings_File("GitBuddy_Settings.txt");
            
            Counter = 0;

            while(getline(Reading_Settings_File, Extracted_Data))
            {
                Extracted_Data = Extracted_Data.substr(Extracted_Data.find(':') + 1);
                Extracted_Data.erase(0, Extracted_Data.find_first_not_of(" "));
                GitBuddy_Settings[Counter] = Extracted_Data;

                Counter++;
            }
        }

        static void Update_Settings_File(vector<string> GitBuddy_Settings)
        {
            CMD::UnHide_File("GitBuddy_Settings.txt");

            ofstream Updating_Settings_File("GitBuddy_Settings.txt");

            Updating_Settings_File << "Auto Push Enabled: " << GitBuddy_Settings[0] << "\n"
                                   << "Auto Push Delay: " << GitBuddy_Settings[1] << "\n"
                                   << "Instant Pull Enabled: " << GitBuddy_Settings[2] << "\n"
                                   << "Git Commit Message: " << GitBuddy_Settings[3] << "\n"
                                   << "Local Copy Generation with Push: " << GitBuddy_Settings[4] << "\n"
                                   << "Local Copy Generation Enabled: " << GitBuddy_Settings[5] << "\n"
                                   << "Local Copy Generation Delay: " << GitBuddy_Settings[6] << "\n"
                                   << "Local Copy Generation PWD: " << GitBuddy_Settings[7] << "\n"
                                   << "Push Local Branch: " << GitBuddy_Settings[8] << "\n"
                                   << "Pull Remote Branch: " << (GitBuddy_Settings.size() > 9 ? GitBuddy_Settings[9] : "main") << "\n";

            Updating_Settings_File.close();

            CMD::Hide_File("GitBuddy_Settings.txt");
        }
};