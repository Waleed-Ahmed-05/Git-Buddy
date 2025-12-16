#pragma once

#include "Libraries.h"

class Git
{
    private:
        
        static void Command(const string& command)
        {
            system(command.c_str());
        }

    public:

        static int Execute_Command(const string& command)
        {
            return system(command.c_str());
        }

        static bool Check_Command(const string& command)
        {
            return (system(command.c_str()) == 0);
        }

        static bool Is_Git_Initialized()
        {
            return Check_Command("git rev-parse --git-dir >nul 2>&1");
        }

        static bool Is_Git_Installed()
        {
            return Check_Command("git --version >nul 2>&1");
        }

        static bool Ping_Network()
        {
            return Check_Command("ping www.google.com -n 1 >nul 2>&1");
        }

        static void Initialize()
        {
            Command("git init");
        }

        static void Branch()
        {
            Command("git branch -m main");
        }

        static void Username(string User_Data)
        {
            // We construct the string directly inside the function call
            Command("git config --local user.name \"" + User_Data + "\"");
        }

        static void Email(string User_Data)
        {
            Command("git config --local user.email \"" + User_Data + "\"");
        }

        static void Repository_Connection(string Username, string Repository, string Token)
        {
            if(Token == "none" || Token == "")
            {
                Command("git remote add origin https://github.com/" + Username + "/" + Repository + ".git");
            }
            else
            {
                Command("git remote add origin https://" + Token + "@github.com/" + Username + "/" + Repository + ".git");
            }
        }

        static void Add_All()
        {
            Command("git add .");
        }

        static void Commit()
        {
            Command("git commit -m \"Pushed via Git-Buddy\"");
        }

        static void Push()
        {
            Command("git push -u origin main");
        }

        static void Pull()
        {
            Command("git pull origin main");
        }

        static int Install_Git_Via_Winget()
        {
            return Execute_Command("winget install --id Git.Git -e --source winget");
        }

        static void Pause()
        {
            Command("pause");
        }
};