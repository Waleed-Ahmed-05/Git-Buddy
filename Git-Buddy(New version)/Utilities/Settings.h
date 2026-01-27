# pragma once

#include "Libraries.h"
#include "Command_Hub.h"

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
                                            "Settings.txt\n"
                                            "\n"
                                            "# Your Ignore Files\n\n"
                                            "*.exe\n";

                Writing_To_GitIgnore_File.close();
            }

            Reading_GitIgnore_File.close();
        }

        static void Create_Settings_File()
        {
            ifstream Reading_Settings_File("Settings.txt");

            if(!Reading_Settings_File)
            {
                ofstream Writing_To_Settings_File("Settings.txt");

                Writing_To_Settings_File << "Auto Push Enabled: 0\n"
                                            "Auto Push Delay Time: 5\n"
                                            "Instant Pull Enabled: 0\n";

                Writing_To_Settings_File.close();

                CMD::Hide_File("Settings.txt");
            }

            Reading_Settings_File.close();
        }
};