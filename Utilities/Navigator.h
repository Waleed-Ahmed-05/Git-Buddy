# pragma once

class Navigator
{
    private:

        static void Enable_ANSI()
        {
            static bool Enabled = false;

            if(!Enabled)
            {
                HANDLE Console_Handle = GetStdHandle(STD_OUTPUT_HANDLE);
                DWORD  Console_Mode   = 0;

                GetConsoleMode(Console_Handle, &Console_Mode);
                Console_Mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(Console_Handle, Console_Mode);

                Enabled = true;
            }
        }

        static void Clear_Screen()
        {
            system("cls");
        }

    public:
        static constexpr const char* PAD = "";

        static void Pause()
        {
            cout << "\n" << PAD << "  \033[90mPress\033[0m \033[93mENTER\033[0m \033[90mto continue...\033[0m";
            cin.get();
        }

    private:

        static void Print_Logo()
        {
            cout << "\033[96m"
                 << "\n"
                 << PAD << "   _____ _____ _______      ____  _    _ _____  _______      __\n"
                 << PAD << "  / ____|_   _|__   __|    |  _ \\| |  | |  __ \\|  __ \\ \\   / / \n"
                 << PAD << " | |  __  | |    | | _____ | |_) | |  | | |  | | |  | \\ \\_/ /  \n"
                 << PAD << " | | |_ | | |    | ||_____||  _ <| |  | | |  | | |  | |\\   /   \n"
                 << PAD << " | |__| |_| |_   | |       | |_) | |__| | |__| | |__| | | |    \n"
                 << PAD << "  \\_____|_____|  |_|       |____/ \\____/|_____/|_____/  |_|    \n"
                 << "\033[0m"
                 << "\033[90m"
                 << PAD << "  ----------------------------------------------------------\n"
                 << PAD << "                  v1.0  |  Your Git Automation Partner      \n"
                 << PAD << "  ----------------------------------------------------------\n"
                 << "\033[0m";
        }

        static void Render_Options(const vector<string>& Options, int Selected)
        {
            for(int i = 0; i < (int)Options.size(); i++)
            {
                cout << "\r\033[2K";

                if(i == Selected)
                {
                    cout << PAD << "  \033[96m>>\033[0m \033[97m" << Options[i] << "\033[0m\n";
                }
                else
                {
                    cout << PAD << "  \033[90m  \033[0m " << Options[i] << "\n";
                }
            }

            cout << "\r\033[2K\n";

            cout << "\r\033[2K" << PAD << "  \033[90m[ \033[93mUP/DN\033[90m Navigate   \033[93mENTER\033[90m Select" << "   \033[93mESC\033[90m Go Back ]\033[0m" << flush;
        }

        static void Render_Toggle(int Selected)
        {
            cout << "\r\033[2K";

            // Keep output layout consistent between redraws: always emit two blank lines
            // then print the toggle on a single centered line using PAD for horizontal padding.
            cout << "\n\n";

            if(Selected == 0)
            {
                cout << PAD << "  \033[96m[ >> Yes ]\033[0m   \033[90m[  No  ]\033[0m  " << "\033[90m[ \033[93mL/R\033[90m Toggle   \033[93mENTER\033[90m Confirm ]\033[0m" << flush;
            }
            else
            {
                cout << PAD << "  \033[90m[  Yes  ]\033[0m   \033[96m[ >> No  ]\033[0m  " << "\033[90m[ \033[93mL/R\033[90m Toggle   \033[93mENTER\033[90m Confirm ]\033[0m" << flush;
            }
        }

    public:

        static void Print_Breadcrumb(const vector<string>& Crumbs)
        {
            cout << "\n" << PAD << "  \033[90m";

            for(int i = 0; i < (int)Crumbs.size(); i++)
            {
                if(i > 0) 
                {
                    cout << " > ";
                }

                cout << "[ " << Crumbs[i] << " ]";
            }

            cout << "\033[0m\n";
        }

        static void Show_Header(const string& Title = "", const vector<string>& Breadcrumb = {})
        {
            Enable_ANSI();
            Clear_Screen();
            Print_Logo();

            if(!Breadcrumb.empty())
            {
                Print_Breadcrumb(Breadcrumb);
            }
            if(!Title.empty())
            {
                cout << "\n" << PAD << "  \033[90m----------------------------------------------------\033[0m\n";
                cout << PAD << "  \033[97m" << Title << "\033[0m\n";
                cout << PAD << "  \033[90m----------------------------------------------------\033[0m\n\n";
            }
        }

        static int Arrow_Menu(const vector<string>& Options, const string& Title, const vector<string>&  Breadcrumb = {})
        {
            Show_Header(Title, Breadcrumb);

            cout << "\033[?25l";

            int Selected = 0;
            int Total    = (int)Options.size();

            Render_Options(Options, Selected);

            while(true)
            {
                if(_kbhit())
                {
                    int Key = _getch();

                    if(Key == 27)
                    {
                        cout << "\033[?25h\n";
                        return -1;
                    }
                    else if(Key == 0 || Key == 224)
                    {
                        int Special = _getch();
                        int Prev    = Selected;

                        if(Special == 72) // Up arrow
                        {
                            Selected = (Selected - 1 + Total) % Total;
                        }
                        else if(Special == 80) // Down arrow
                        {
                            Selected = (Selected + 1) % Total;
                        }

                        if(Prev != Selected)
                        {
                            cout << "\033[" << Total + 1 << "A";
                            Render_Options(Options, Selected);
                        }
                    }
                    else if(Key == 13)
                    {
                        cout << "\033[?25h\n";
                        return Selected;
                    }
                }

                this_thread::sleep_for(chrono::milliseconds(10));
            }
        }

        static bool Arrow_Toggle(const string&         Question, const vector<string>& Breadcrumb = {})
        {
            Show_Header(Question, Breadcrumb);

            cout << "\033[?25l";

            int Selected = 0;

            Render_Toggle(Selected);

            while(true)
            {
                if(_kbhit())
                {
                    int Key = _getch();

                    if(Key == 27)
                    {
                        cout << "\033[?25h\n";
                        return false;
                    }
                    else if(Key == 0 || Key == 224)
                    {
                        int Special = _getch();
                        int Prev    = Selected;

                        if(Special == 75 || Special == 72)
                        {
                            Selected = 0;
                        }
                        else if(Special == 77 || Special == 80)
                        {
                            Selected = 1;
                        }

                        if(Prev != Selected)
                        {
                            // Toggle rendering occupies two lines (we printed two blank lines
                            // then one content line). Move cursor up before re-rendering.
                            cout << "\033[2A";
                            Render_Toggle(Selected);
                        }
                    }
                    else if(Key == 13)
                    {
                        cout << "\033[?25h\n";
                        return Selected == 0;
                    }
                }

                this_thread::sleep_for(chrono::milliseconds(10));
            }
        }
};


