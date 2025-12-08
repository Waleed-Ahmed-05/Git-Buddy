#pragma once
#include "Libraries.h"

class Git
{
    private:
        
        static void Execute(const string& command)
        {
            system(command.c_str());
        }
    public:

        static void Initialize()
        {
            Execute("git init");
        }

        static void Branch()
        {
            Execute("git branch -m main");
        }

        static void Username(std::string User_Data)
        {
            // We construct the string directly inside the function call
            Execute("git config --local user.name \"" + User_Data + "\"");
        }

        static void Email(std::string User_Data)
        {
            Execute("git config --local user.email \"" + User_Data + "\"");
        }

        static void Repository_Connection(std::string Username, std::string Repository, std::string Token)
        {
            std::string RemoteURL;

            if(Token == "none" || Token == "")
            {
                RemoteURL = "https://github.com/" + Username + "/" + Repository + ".git";
            }
            else
            {
                RemoteURL = "https://" + Token + "@github.com/" + Username + "/" + Repository + ".git";
            }

            Execute("git remote add origin " + RemoteURL);
        }

        static void Add_All()
        {
            Execute("git add .");
        }

        static void Commit()
        {
            Execute("git commit -m \"Pushed via Git-Buddy\"");
        }

        static void Push()
        {
            Execute("git push -u origin main");
        }

        static void Pull()
        {
            Execute("git pull origin main");
        }
};