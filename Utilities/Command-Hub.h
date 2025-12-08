#include "Libraries.h"

class Git
{
    public:

        static void Initialize()
        {
            system("git init");
        }

        static void Branch()
        {
            system("git branch -m main");
        }

        static void Username(string User_Data)
        {
            string Command = "git config --local user.name" + User_Data; 
            system(Command.c_str());
        }

        static void Email(string User_Data)
        {
            string Command = "git config --local user.email" + User_Data; 
            system(Command.c_str());
        }

        static void Repository_Connection(string Username, string Repository, string Token)
        {
            string Command;

            if(Token == "none")
            {
                Command = "git remote add origin https://github.com/" + Username + "/" + Repository + ".git";
            }
            else
            {
                Command = "git remote add origin https://"+ Token +"@github.com/" + Username + "/" + Repository + ".git";
            }

            system(Command.c_str());
        }

        static void Add_All()
        {
            system("git add .");
        }

        static void Commit()
        {
            system("git commit -m \"Pushed via Git-Buddy\"");
        }

        static void Push()
        {
            system("git push -u origin main");
        }

        static void Pull()
        {
            system("git pull origin main");
        }
};