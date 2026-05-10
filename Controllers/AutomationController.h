#pragma once
#include "../Core/AppState.h"
#include "../Git_Auto_Sync.h"
#include <thread>

class AutomationController {
public:
    // Returns "" on success, or an error string describing what's missing.
    static std::string ValidatePrerequisites() {
        const AppSettings& s = g_state.settings;

        bool any_enabled = s.auto_push_enabled || s.instant_pull_enabled || s.lcg_enabled;
        if (!any_enabled)
            return "No automation mode is enabled. Enable at least one option in Settings.";

        if (s.auto_push_enabled) {
            if (s.push_branch.empty() || s.push_branch == "Select Branch")
                return "Auto-Push: No target branch selected. Go to Settings and choose a push branch.";
            if (s.auto_push_delay < 1)
                return "Auto-Push: Delay must be at least 1 minute.";
        }

        if (s.instant_pull_enabled) {
            if (s.pull_branch.empty())
                return "Auto-Pull: No pull branch configured. Set the pull branch in Settings.";
        }

        if ((s.lcg_enabled || s.lcg_with_push)) {
            if (s.lcg_path.empty() || s.lcg_path == "NO PWD DEFINED")
                return "Local Copy Generation: No backup directory set. Select a folder in Settings.";
            if (!s.lcg_enabled && !s.lcg_with_push)
                return "Local Copy Generation: Choose a trigger mode (Sync with Push or Time Based).";
        }

        if (!CMD::Is_Git_Initialized())
            return "Git repository not initialized in this folder. Use 'GitHub Setup' first.";

        return ""; // all good
    }

    static void StartAutomation() {
        if (g_state.automation_running) {
            g_state.SetToast("Automation is already running.");
            return;
        }

        std::string err = ValidatePrerequisites();
        if (!err.empty()) {
            // Write to log
            {
                std::lock_guard<std::mutex> lk(g_state.log_mutex);
                g_state.console_logs += "[ERROR] " + err + "\n";
            }
            // Show toast + popup flag
            g_state.SetToast("Error: " + err);
            g_state.show_error_popup = true;
            g_state.error_popup_message = err;
            return;
        }

        g_state.termination_status = true;
        g_state.automation_running = true;
        {
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            g_state.console_logs += "[INFO] Automation started.\n";
        }
        g_state.SetToast("Automation Started!");

        std::thread auto_thread([]() {
            if (g_state.settings.lcg_enabled && !g_state.settings.lcg_with_push && !g_state.settings.auto_push_enabled) {
                Automation::LCG_Thread(g_state.settings, "main", 0, std::ref(g_state.termination_status));
            } else {
                if (g_state.settings.lcg_enabled && !g_state.settings.lcg_with_push) {
                    std::thread lcg_t([](AppSettings& s, std::atomic<bool>& t) {
                        Automation::LCG_Thread(s, "main", 0, t);
                    }, std::ref(g_state.settings), std::ref(g_state.termination_status));
                    lcg_t.detach();
                }
                Automation::Git_Auto_Sync(g_state.settings, std::ref(g_state.termination_status), 0,
                                          g_state.settings.push_branch);
            }
            g_state.automation_running = false;
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            g_state.console_logs += "[INFO] Automation thread finished.\n";
        });
        auto_thread.detach();
    }

    static void StopAutomation() {
        if (!g_state.automation_running) return;
        g_state.termination_status = false;
        g_state.automation_running = false;
        {
            std::lock_guard<std::mutex> lk(g_state.log_mutex);
            g_state.console_logs += "[INFO] Automation stopped by user.\n";
        }
        g_state.SetToast("Automation Stopped.");
    }
};
