#pragma once
#include <string>
#include <vector>
#include <cstdio>

// ---------------------------------------------------------------------------
// GitQuery — All real-time git data reads go through here.
// Every function returns live data from the running git process.
// No hardcoding. No fallback invented data.
// ---------------------------------------------------------------------------
namespace GitQuery {

    // ---- Low-level helper: run a command, return all stdout lines ----------
    static std::vector<std::string> RunLines(const std::string& cmd) {
        std::vector<std::string> out;
        FILE* pipe = _popen((cmd + " 2>nul").c_str(), "r");
        if (!pipe) return out;
        char buf[512];
        while (fgets(buf, sizeof(buf), pipe)) {
            std::string line = buf;
            while (!line.empty() && (line.back() == '\n' || line.back() == '\r' || line.back() == ' '))
                line.pop_back();
            if (!line.empty()) out.push_back(line);
        }
        _pclose(pipe);
        return out;
    }

    // ---- Low-level helper: run a command, return trimmed first line --------
    static std::string RunSingle(const std::string& cmd) {
        auto lines = RunLines(cmd);
        return lines.empty() ? "" : lines[0];
    }

    // ---- Is git initialised in the current working directory? -------------
    static bool IsGitRepo() {
        FILE* p = _popen("git rev-parse --git-dir >nul 2>&1", "r");
        if (!p) return false;
        int rc = _pclose(p);
        return rc == 0;
    }

    // ---- Currently checked-out branch -------------------------------------
    static std::string CurrentBranch() {
        return RunSingle("git branch --show-current");
    }

    // ---- Name of the working-directory (last component of git root) -------
    static std::string CurrentRepoName() {
        std::string root = RunSingle("git rev-parse --show-toplevel");
        if (root.empty()) return "(no repo)";
        // Strip everything up to and including the last slash
        size_t pos = root.find_last_of("/\\");
        return (pos != std::string::npos) ? root.substr(pos + 1) : root;
    }

    // ---- All local + remote branches (deduplicated, no HEAD) ---------------
    static std::vector<std::string> AllBranches() {
        auto raw = RunLines("git branch -a --format=%(refname:short)");
        std::vector<std::string> result;
        for (auto& b : raw) {
            std::string name = b;
            // Collapse "origin/X" → "X"
            auto pos = name.find("origin/");
            if (pos != std::string::npos) name = name.substr(pos + 7);
            // Skip HEAD aliases
            if (name.find("HEAD") != std::string::npos) continue;
            // Deduplicate
            bool dup = false;
            for (auto& e : result) if (e == name) { dup = true; break; }
            if (!dup) result.push_back(name);
        }
        return result;
    }

    // ---- Local branches only -----------------------------------------------
    static std::vector<std::string> LocalBranches() {
        auto raw = RunLines("git branch --format=%(refname:short)");
        return raw;
    }

    // ---- Remote branches only (short names, no "origin/") ------------------
    static std::vector<std::string> RemoteBranches() {
        auto raw = RunLines("git branch -r --format=%(refname:short)");
        std::vector<std::string> result;
        for (auto& b : raw) {
            std::string name = b;
            auto pos = name.find("origin/");
            if (pos != std::string::npos) name = name.substr(pos + 7);
            if (name.find("HEAD") != std::string::npos) continue;
            result.push_back(name);
        }
        return result;
    }

    // ---- git config --local user.name  (live) -----------------------------
    static std::string ConfigUsername() {
        return RunSingle("git config --local user.name");
    }

    // ---- git config --local user.email  (live) ----------------------------
    static std::string ConfigEmail() {
        return RunSingle("git config --local user.email");
    }

    // ---- Remote origin URL  -----------------------------------------------
    static std::string RemoteOriginUrl() {
        return RunSingle("git remote get-url origin");
    }

    // ---- Repo name extracted from remote URL (fallback to folder name) -----
    static std::string RepoNameFromRemote() {
        std::string url = RemoteOriginUrl();
        if (url.empty()) return CurrentRepoName();
        size_t dot = url.rfind(".git");
        if (dot != std::string::npos) url = url.substr(0, dot);
        size_t slash = url.rfind('/');
        return (slash != std::string::npos) ? url.substr(slash + 1) : url;
    }

    // ---- Last commit hash (short) -----------------------------------------
    static std::string LastCommitHash() {
        return RunSingle("git rev-parse --short HEAD");
    }

    // ---- Last commit message ----------------------------------------------
    static std::string LastCommitMessage() {
        return RunSingle("git log -1 --pretty=%s");
    }

    // ---- Uncommitted file count -------------------------------------------
    static int UncommittedCount() {
        auto lines = RunLines("git status --porcelain");
        return (int)lines.size();
    }

    // ---- Switch branch (checkout) -----------------------------------------
    // Returns {success, error_message}
    static std::pair<bool, std::string> CheckoutBranch(const std::string& branch) {
        if (branch.empty()) return {false, "Branch name is empty"};
        
        std::string cmd = "git checkout \"" + branch + "\"";
        std::string output;
        FILE* p = _popen((cmd + " 2>&1").c_str(), "r");
        if (!p) return {false, "Could not start git process"};
        
        char buf[512];
        while (fgets(buf, sizeof(buf), p)) output += buf;
        int rc = _pclose(p);
        
        if (rc == 0) return {true, ""};
        return {false, output};
    }

    // ---- Execute a git/system command and capture output for the log ------
    static std::string ExecuteCapture(const std::string& cmd) {
        std::string out;
        FILE* pipe = _popen((cmd + " 2>&1").c_str(), "r");
        if (!pipe) return "[error: could not spawn process]";
        char buf[512];
        while (fgets(buf, sizeof(buf), pipe)) out += buf;
        _pclose(pipe);
        return out;
    }

    // ---- Create and Switch to a New Branch --------------------------------
    // Returns {success, error_message}
    static std::pair<bool, std::string> CreateBranch(const std::string& branch) {
        if (branch.empty()) return {false, "Branch name is empty"};
        
        std::string cmd = "git checkout -b \"" + branch + "\"";
        std::string output;
        FILE* p = _popen((cmd + " 2>&1").c_str(), "r");
        if (!p) return {false, "Could not start git process"};
        
        char buf[512];
        while (fgets(buf, sizeof(buf), p)) output += buf;
        int rc = _pclose(p);
        
        if (rc == 0) return {true, ""};
        return {false, output};
    }
} // namespace GitQuery
