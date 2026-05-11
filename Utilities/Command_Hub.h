#pragma once
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>

using namespace std;

class Git
{
    public:

        static void Initialize()
        {
            system("git init");
        }

        static void Branch_Default()
        {
            system("git branch -m main");
        }

        static void Configure_Username(string Username)
        {
            system(("git config --local user.name \"" + Username + "\"").c_str());
        }

        static void Configure_Email(string Email)
        {
            system(("git config --local user.email \"" + Email + "\"").c_str());
        }

        static void Configure_Repository(string Username, string Repository_Name, string Token)
        {
            // Remove existing origin if it exists to avoid "remote origin already exists" error
            system("git remote remove origin > nul 2>&1");

            string url;
            if(Token == "NONE" || Token == "none" || Token == "null" || Token == "NULL" || Token == "" || Token == " ")
            {
                url = "https://github.com/" + Username + "/" + Repository_Name + ".git";
            }
            else
            {
                url = "https://" + Token + "@github.com/" + Username + "/" + Repository_Name + ".git";
            }
            
            // Quote the URL to handle spaces or special characters
            system(("git remote add origin \"" + url + "\" > nul 2>&1").c_str());
        }

        static void Pull(string Branch)
        {
            system(("git pull origin \"" + Branch + "\"").c_str());
        }

        static void Add_All()
        {
            system("git add .");
        }

        static void Commit(string Message)
        {
            system(("git commit -m \"" + Message + "\"").c_str());
        }

        static void Push(string Branch)
        {
            system(("git push -u origin \"" + Branch + "\"").c_str());
        }

        static void Get_Git_Branch()
        {
            system("git branch --show-current > Branch.txt");
        }

        static void Get_Git_Local_Branches()
        {
            system("git branch > Local_Branches.txt");
        }

        static void Get_Git_All_Branches()
        {
            system("git fetch --all > nul 2>&1");
            system("git branch -a > All_Branches.txt");
        }

        static void Clone_Branch_History(string Username, string Repository_Name)
        {
            string url = "https://github.com/" + Username + "/" + Repository_Name + ".git";
            system(("git clone --filter=blob:none --no-checkout \"" + url + "\"").c_str());
        }

        static void Initiate_Checkout(string Repository_Name, string Content, string Branch)
        {
            system(("cd \"" + Repository_Name + "\" && git sparse-checkout init --no-cone && git sparse-checkout set \"" + Content + "\" && git checkout \"" + Branch + "\"").c_str());
        }

        static bool Check_Remote_Branch_Exists(string Branch)
        {
            return system(("git ls-remote --exit-code --heads origin \"" + Branch + "\" > nul 2>&1").c_str()) == 0;
        }
};

class CMD
{
    public:

        static void Hide_File(string File_Name)
        {
            system(("attrib +h " + File_Name).c_str());
        }

        static void UnHide_File(string File_Name)
        {
            system(("attrib -h " + File_Name).c_str());
        }

        static void Pause()
        {
            system("pause");
        }

        static void Remove_File(string File_Name)
        {
            system(("del " + File_Name).c_str());
        }

        static void Remove_Directory(string PWD, string Directory_Name)
        {
            system(("rmdir \"" + PWD + "\\" + Directory_Name + "\" /s /q").c_str());
        }

        static void Rename_Directory(string PWD, string Old_Directory_Name, string New_Directory_Name)
        {
            system(("cd \"" + PWD + "\" && RENAME \"" + Old_Directory_Name + "\" \"" + New_Directory_Name + "\"").c_str());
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
            system("echo GitBuddy_Settings.txt >> .git/info/exclude && echo *.exe >> .git/info/exclude && echo ai_settings.config >> .git/info/exclude && echo *.log >> .git/info/exclude && echo imgui.ini >> .git/info/exclude ");
        }

        static bool Is_Repository_Valid(string Username, string Repository_Name, string Token = "NONE")
        {
            string url;
            if (Token == "NONE" || Token == "none" || Token == "null" || Token == "NULL" || Token == "" || Token == " ")
            {
                url = "https://github.com/" + Username + "/" + Repository_Name + ".git";
            }
            else
            {
                url = "https://" + Token + "@github.com/" + Username + "/" + Repository_Name + ".git";
            }
            return system(("git ls-remote \"" + url + "\" HEAD > nul 2>&1").c_str()) == 0;
        }

        static void Remove_Git_Config_Folder()
        {
            system("rmdir /s /q .git");
        }

        static bool Execute_CLI_Command(string Command)
        {
            return system(Command.c_str()) == 0;
        }

        static bool Is_PWD_Valid(string PWD)
        {
            if (PWD.empty() || PWD == "Choose a checkout directory") return false;
            // system() returns 0 on success. !0 is true.
            return system(("cd /d \"" + PWD + "\" > nul 2>&1").c_str()) == 0;
        }

        static void Generate_Copy(string PWD, string Time_Stamp)
        {
            system(("robocopy . \"" + PWD + "\\" + Time_Stamp + "\" /MIR /Z /J /NS /NP /NC /NJH /NDL /MT:5 /NFL /W:20 /R:3 /XF \"GitBuddy_Settings.txt\" \"Main.exe\" /XD .git").c_str());
        }

        static void Check_Generation_Stack(string PWD)
        {
            system(("dir " + PWD + " /ad /b 2>nul | find /c /v \"\" > \"Count.txt\"").c_str());
        }

        static void Get_Oldest_Backup_Stack(string PWD)
        {
            system(("dir " + PWD + "/ad /b /od | findstr /n . | findstr ^1 > \"Oldest.txt\"").c_str());
        }

        static void Finish_Checkout(string Repository_Name)
        {
            system(("cd " + Repository_Name + " && rmdir /s /q .git").c_str());
        }

        static void Move_Checkout(string Repository_Name, string PWD)
        {
            // Robocopy handles path joining better if we avoid double backslashes at the end
            string dest = PWD;
            if (!dest.empty() && (dest.back() == '\\' || dest.back() == '/')) dest.pop_back();
            
            system(("robocopy \"" + Repository_Name + "\" \"" + dest + "\\" + Repository_Name + "\" /MIR /MOVE /NFL /NDL /NJH /NJS > nul 2>&1").c_str());
        }
};