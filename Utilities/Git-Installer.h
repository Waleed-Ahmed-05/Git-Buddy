#pragma once

#include "Libraries.h"
#include "Command-Hub.h"

class Git_Installer
{
    public:

        static void Ensure_Git_Installation()
        {
            if(!Git::Is_Git_Installed())
            {
                Install_Git();
            }
        }

        static void Install_Git()
        {
            cout << "\nGit is not installed on your system. Installing Git using winget...\n\n";

            int Result = Git::Install_Git_Via_Winget();

            if(Result == 0)
            {
                cout << "\nGit has been successfully installed.\nPlease restart the program to continue.\n";
                Git::Pause();
            }
            else
            {
                cout << "\nFailed to install Git. Please install it manually from https://git-scm.com\n";
                Git::Pause();
                exit(1);
            }
        }
};