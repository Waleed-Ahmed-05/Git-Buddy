# pragma once

class Settings
{
    public:

        static void Create_GitIgnore_File()
        {
            ifstream Reading_GitIgnore_File(".gitignore");

            if(!Reading_GitIgnore_File)
            {
                ofstream Writing_To_GitIgnore_File(".gitignore");

                Writing_To_GitIgnore_File << "# Git-Buddy Ignore Files\n\n"
                                            "GitBuddy_Settings.txt\n"
                                            "\n"
                                            "# Your Ignore Files\n\n"
                                            "*.exe\n";

                Writing_To_GitIgnore_File.close();
            }

            Reading_GitIgnore_File.close();
        }

        static void Create_Settings_File(vector<string>& GitBuddy_Settings, bool& Loop)
        {
            ifstream Reading_Settings_File("GitBuddy_Settings.txt");

            if(!Reading_Settings_File)
            {
                ofstream Writing_To_Settings_File("GitBuddy_Settings.txt");

                Writing_To_Settings_File << "Auto Push Enabled: 0\n"
                                            "Auto Push Delay: 5\n"
                                            "Instant Pull Enabled: 0\n"
                                            "Git Commit Message: Pushed via Git-Buddy\n";

                Writing_To_Settings_File.close();

                GitBuddy_Settings[0] = "0";
                GitBuddy_Settings[1] = "5";
                GitBuddy_Settings[2] = "0";
                GitBuddy_Settings[3] = "Pushed via Git-Buddy";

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
                                    << "Git Commit Message: " << GitBuddy_Settings[3] << "\n";

            Updating_Settings_File.close();

            CMD::Hide_File("GitBuddy_Settings.txt");
        }
};