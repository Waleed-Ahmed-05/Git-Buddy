# pragma once

class Git
{
    public:

        static void Initialize()
        {
            system("git init > nul 2>&1");
        }

        static void Branch_Default()
        {
            system("git branch -m main > nul 2>&1");
        }

        static void Configure_Username(string Username)
        {
            system(("git config --local user.name \"" + Username + "\" > nul 2>&1").c_str());
        }

        static void Configure_Email(string Email)
        {
            system(("git config --local user.email \"" + Email + "\" > nul 2>&1").c_str());
        }

        static void Configure_Repository(string Username, string Repository_Name, string Token)
        {
            if(Token == "NONE" || Token == "none")
            {
                system(("git remote add origin https://github.com/" + Username + "/" + Repository_Name + ".git > nul 2>&1").c_str());
            }
            else
            {
                system(("git remote add origin https://" + Token + "@github.com/" + Username + "/" + Repository_Name + ".git > nul 2>&1").c_str());
            }
        }

        static void Pull(string Branch)
        {
            system(("git pull origin " + Branch + " > nul 2>&1").c_str());
        }

        static void Add_All()
        {
            system("git add . > nul 2>&1");
        }

        static void Commit(string Message)
        {
            system(("git commit -m \"" + Message + "\" > nul 2>&1").c_str());
        }

        static void Push(string Branch)
        {
            system(("git push -u origin " + Branch + " > nul 2>&1").c_str());
        }

        static void Get_Git_Branch()
        {
            system("git branch --show-current > Branch.txt");
        }

        static void Clone_Branch_History(string Username, string Repository_Name)
        {
            system(("git clone --filter=blob:none --no-checkout https://github.com/" + Username + "/" + Repository_Name + ".git > nul 2>&1").c_str());
        }

        static void Initiate_Checkout(string Repository_Name, string Content, string Branch)
        {
            system(("cd " + Repository_Name + " && git sparse-checkout init --no-cone > nul 2>&1 && git sparse-checkout set \"" + Content + "\" > nul 2>&1 && git checkout " + Branch + " > nul 2>&1").c_str());
        }
};

class CMD
{
    public:

        static void Hide_File(string File_Name)
        {
            system(("attrib +h " + File_Name + " > nul 2>&1").c_str());
        }

        static void UnHide_File(string File_Name)
        {
            system(("attrib -h " + File_Name + " > nul 2>&1").c_str());
        }

        static void Pause()
        {
            system("pause");
        }

        static void Remove_File(string File_Name)
        {
            system(("del " + File_Name + " > nul 2>&1").c_str());
        }

        static void Remove_Directory(string PWD, string Directory_Name)
        {
            system(("rmdir \"" + PWD + "\\" + Directory_Name + "\" /s /q > nul 2>&1").c_str());
        }

        static void Rename_Directory(string PWD, string Old_Directory_Name, string New_Directory_Name)
        {
            system(("cd \"" + PWD + "\" && RENAME \"" + Old_Directory_Name + "\" \"" + New_Directory_Name + "\" > nul 2>&1").c_str());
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
            system("echo GitBuddy_Settings.txt >> .git/info/exclude && echo Main.exe >> .git/info/exclude > nul 2>&1");
        }

        static bool Is_Repository_Valid(string Username, string Repository_Name)
        {
            return system(("git ls-remote https://github.com/" + Username + "/" + Repository_Name + ".git HEAD > nul 2>&1").c_str());
        }

        static void Remove_Git_Config_Folder()
        {
            system("rmdir /s /q .git > nul 2>&1");
        }

        static void Execute_CLI_Command(string Command)
        {
            system(Command.c_str());
        }

        static bool Is_PWD_Valid(string PWD)
        {
            return system(("cd " + PWD + " > nul 2>&1").c_str());
        }

        static void Generate_Copy(string PWD, string Time_Stamp)
        {
            system(("robocopy . \"" + PWD + "\\" + Time_Stamp + "\" /MIR /Z /J /NS /NP /NC /NJH /NDL /MT:5 /NFL /W:20 /R:3 /XF \"GitBuddy_Settings.txt\" \"Main.exe\" /XD .git > nul 2>&1").c_str());
        }

        static void Check_Generation_Stack(string PWD)
        {
            system(("dir \"" + PWD + "\" /a:d /b 2>nul | find /c /v \"\" > \"Count.txt\"").c_str());
        }

        static void Get_Oldest_Backup_Stack(string PWD)
        {
            system(("dir \"" + PWD + "\" /a:d /b /o:d 2>nul | findstr /n . | findstr \"^1:\" > \"Oldest.txt\"").c_str());
        }

        static void Finish_Checkout(string Repository_Name)
        {
            system(("cd " + Repository_Name + " && rmdir /s /q .git > nul 2>&1").c_str());
        }

        static void Move_Checkout(string Repository_Name, string PWD)
        {
            system(("robocopy \"" + Repository_Name + "\" \"" + PWD + "\\" + Repository_Name + "\" /MIR /MOVE > nul 2>&1").c_str());
        }
};