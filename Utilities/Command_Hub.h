# pragma once

class Git
{
    private:
        
        static void Command(string EXE)
        {
            system(EXE.c_str());
        }

    public:

        static void Initialize()
        {
            Command("git init");
        }

        static void Branch_Default()
        {
            Command("git branch -m main");
        }

        static void Configure_Username(string Username)
        {
            Command("git config --local user.name \"" + Username + "\"");
        }

        static void Configure_Email(string Email)
        {
            Command("git config --local user.email \"" + Email + "\"");
        }

        static void Configure_Repository(string Username, string Repository_Name, string Token)
        {
            if(Token == "NONE" || Token == "none")
            {
                Command("git remote add origin https://github.com/" + Username + "/" + Repository_Name + ".git");
            }
            else
            {
                Command("git remote add origin https://" + Token + "@github.com/" + Username + "/" + Repository_Name + ".git");
            }
        }

        static void Pull(string Branch)
        {
            Command("git pull origin " + Branch);
        }

        static void Add_All()
        {
            Command("git add .");
        }

        static void Commit(string Message)
        {
            Command("git commit -m \"" + Message + "\"");
        }

        static void Push(string Branch)
        {
            Command("git push -u origin " + Branch);
        }

        static void Get_Git_Branch()
        {
            Command("git branch --show-current > Branch.txt");
        }
};

class CMD
{
    private:
        
        static void Command(string EXE)
        {
            system(EXE.c_str());
        }

    public:

        static void Hide_File(string File_Name)
        {
            Command("attrib +h " + File_Name);
        }

        static void UnHide_File(string File_Name)
        {
            Command("attrib -h " + File_Name);
        }

        static void Pause()
        {
            Command("pause");
        }

        static void Remove_File(string File_Name)
        {
            Command("del " + File_Name);
        }

        static bool Check_Network_Connection()
        {
            return system("ping www.google.com -n 1 >nul 2>&1");
        }

        static bool Is_Git_Initialized()
        {
            return system("git rev-parse --git-dir >nul 2>&1") == 0;
        }

        static bool Is_Git_Installed()
        {
            return system("git --version >nul 2>&1") == 0;
        }
        
        static int Install_Git_Via_Winget()
        {
            return system("winget install --id Git.Git -e --source winget");
        }

        static void Exclude_GBLocal_Files()
        {
            system("echo GitBuddy_Settings.txt >> .git/info/exclude && echo Main.exe >> .git/info/exclude");
        }

        static bool Is_Repository_Valid(string Username, string Repository_Name)
        {
            return system(("git ls-remote https://github.com/" + Username + "/" + Repository_Name + ".git").c_str());
        }

        static void Remove_Git_Config_Folder()
        {
            system("rmdir /s /q .git");
        }
};