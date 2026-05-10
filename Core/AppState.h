#pragma once
#include <string>
#include <vector>
#include <atomic>
#include <mutex>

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
    // Selected view: 0 = start, 1 = repo parser, 2 = settings, 3 = configure github, 4 = AI features
    int selected_view = 2; 

    AppSettings settings;
    std::vector<std::string> github_credentials = std::vector<std::string>(5);

    std::atomic<bool> termination_status{true};
    bool automation_running = false;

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

    // UI States — populated at runtime by GitQuery, never hardcoded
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
    bool force_branch_refresh = false;

    // Feedback System
    std::string toast_message = "";
    float toast_timer = 0.0f;
    bool is_dark_mode = true;

    // Error popup
    bool show_error_popup = false;
    std::string error_popup_message = "";

    void SetToast(const std::string& message) {
        toast_message = message;
        toast_timer = 3.0f; 
    }

    void ApplyTheme();
};

extern AppState g_state;
