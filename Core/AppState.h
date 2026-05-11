#pragma once
#include <string>
#include <vector>
#include <atomic>
#include <mutex>
#include <map>
#include "Types.h"

struct AppSettings {
    bool auto_push_enabled = false;
    int auto_push_delay = 5;
    bool instant_pull_enabled = false;
    std::string commit_message = "Pushed via Git-Buddy";
    bool lcg_with_push = false;
    bool lcg_enabled = false;
    int lcg_delay = 30;
    std::string lcg_path = "NO PWD DEFINED";
    std::string push_branch = "main";
    std::string pull_branch = "main";
};

struct AppState {
    int selected_view = 2; // Default to Settings
    AppSettings settings;
    std::vector<std::string> github_credentials = std::vector<std::string>(5);

    std::atomic<bool> termination_status{true};
    std::atomic<bool> automation_running{false};

    // Tracking for Intelligence tasks
    std::atomic<bool> is_analyzing_branch{false};
    std::atomic<bool> is_finding_hotspots{false};
    std::atomic<bool> is_scanning_security{false};
    std::atomic<bool> is_simulating{false};

    // Log Redirection
    std::mutex log_mutex;
    std::string console_logs;

    // UI Buffers for inputs
    char commit_message_buf[512] = "";
    
    // Repo Parser Inputs
    char rp_name[256] = "";
    char rp_owner[256] = "";
    char rp_extract[256] = "";
    char rp_branch[256] = "";
    std::string rp_checkout_dir = "Choose a checkout directory";

    // Github Config Inputs
    char gc_username[128] = "";
    char gc_email[128] = "";
    char gc_repo[128] = "";
    char gc_token[128] = "";

    // UI States
    std::string current_repo = "";
    std::string current_branch = "";
    std::string pr_number = "";
    std::string last_fetched = "Never";
    
    char user_name[128] = "";
    char user_email[128] = "";
    char commit_summary[256] = "";
    char commit_description[512] = "";

    bool show_clone_dialog = false;
    bool show_new_branch_dialog = false;
    bool show_settings_dialog = false;
    bool show_manage_remotes = false;
    char clone_url[512] = "";
    char new_branch_name[128] = "";
    char remote_name[128] = "";
    char remote_url[512] = "";
    
    // Animation states
    float anim_timer = 1.0f;
    int prev_view = 2;
    float sidebar_anim = 0.0f;
    
    // ===== AI FEATURES =====
    char ai_api_key[512] = "";
    bool ai_initialized = false;
    std::string ai_status_message = "";
    std::string ai_status_prev = "";
    bool ai_status_is_error = false;
    bool ai_operation_running = false;
    std::mutex ai_mutex; 
    
    // Documentation generation
    int doc_generation_type = 0; 
    char target_file[256] = "";
    char doc_save_path[512] = "";
    char commit_hash[256] = "";
    std::string generated_doc_preview = "";
    std::string ai_pr_description = "";
    std::string ai_code_review = "";
    std::string ai_repo_explanation = "";
    std::string ai_conflict_resolution = "";
    bool force_branch_refresh = false;

    // Intelligence & Security Data
    std::vector<SecretFinding> security_findings;
    std::vector<FileHotspot> hotspots;
    BranchHealth current_branch_health;
    std::string command_simulation_output;

    // Feedback System
    std::string toast_message = "";
    float toast_timer = 0.0f;
    bool is_dark_mode = true;

    // Error popup
    bool show_error_popup = false;
    std::string error_popup_message = "";

    void SetToast(const std::string& message) {
        toast_message = message;
        toast_timer = 4.0f;
    }

    void LogToConsole(const std::string& message, const std::string& type = "INFO") {
        std::lock_guard<std::mutex> lk(log_mutex);
        std::string prefix = "[" + type + "] ";
        if (type == "CMD") prefix = "> ";
        console_logs += prefix + message + "\n";
    }

    void ApplyTheme();
};

extern AppState g_state;
