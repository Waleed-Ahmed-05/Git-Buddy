#include "GitChangeAnalyzer.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdlib>
#include <algorithm>

std::vector<std::string> GitChangeAnalyzer::GetModifiedFiles()
{
    std::vector<std::string> files;

    // Get unstaged modified files
    system("git diff --name-only > .git_modified.txt 2>&1");

    std::ifstream file(".git_modified.txt");
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != " ")
            {
                files.push_back(line);
            }
        }
        file.close();
        system("del .git_modified.txt >nul 2>&1");
    }

    return files;
}

std::vector<std::string> GitChangeAnalyzer::GetStagedFiles()
{
    std::vector<std::string> files;

    // Get staged files
    system("git diff --cached --name-only > .git_staged.txt 2>&1");

    std::ifstream file(".git_staged.txt");
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != " ")
            {
                files.push_back(line);
            }
        }
        file.close();
        system("del .git_staged.txt >nul 2>&1");
    }

    return files;
}

std::string GitChangeAnalyzer::GetFileDiff(const std::string& file_path)
{
    std::string cmd = "git diff \"" + file_path + "\" > .git_file_diff.txt 2>&1";
    system(cmd.c_str());

    std::ifstream file(".git_file_diff.txt");
    std::string result;

    if (file.is_open())
    {
        std::stringstream buffer;
        buffer << file.rdbuf();
        result = buffer.str();
        file.close();
        system("del .git_file_diff.txt >nul 2>&1");
    }

    return result;
}

std::vector<std::string> GitChangeAnalyzer::GetFileChangesForAI()
{
    std::vector<std::string> changes;

    // Get staged files first (priority)
    auto staged = GetStagedFiles();
    for (const auto& file : staged)
    {
        changes.push_back("Modified: " + file);
    }

    // Get modified files
    auto modified = GetModifiedFiles();
    for (const auto& file : modified)
    {
        // Check if not already in staged
        if (std::find(staged.begin(), staged.end(), file) == staged.end())
        {
            changes.push_back("Modified: " + file);
        }
    }

    // Get untracked files
    system("git ls-files --others --exclude-standard > .git_untracked.txt 2>&1");

    std::ifstream file(".git_untracked.txt");
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != " ")
            {
                changes.push_back("Added: " + line);
            }
        }
        file.close();
        system("del .git_untracked.txt >nul 2>&1");
    }

    // Get deleted files
    system("git diff --name-only --diff-filter=D > .git_deleted.txt 2>&1");

    file.open(".git_deleted.txt");
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != " ")
            {
                changes.push_back("Deleted: " + line);
            }
        }
        file.close();
        system("del .git_deleted.txt >nul 2>&1");
    }

    return changes;
}

std::vector<std::string> GitChangeAnalyzer::GetCommitHistory(int count)
{
    std::vector<std::string> commits;

    std::string cmd = "git log --oneline -n " + std::to_string(count) + " > .git_history.txt 2>&1";
    system(cmd.c_str());

    std::ifstream file(".git_history.txt");
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != " ")
            {
                commits.push_back(line);
            }
        }
        file.close();
        system("del .git_history.txt >nul 2>&1");
    }

    return commits;
}

std::string GitChangeAnalyzer::GetCommitDiff(const std::string& commit_hash)
{
    std::string cmd = "git show " + commit_hash + " > .git_commit_diff.txt 2>&1";
    system(cmd.c_str());

    std::ifstream file(".git_commit_diff.txt");
    std::string result;

    if (file.is_open())
    {
        std::stringstream buffer;
        buffer << file.rdbuf();
        result = buffer.str();
        file.close();
        system("del .git_commit_diff.txt >nul 2>&1");
    }

    return result;
}

std::string GitChangeAnalyzer::GetStagedDiff()
{
    system("git diff --cached > .git_staged_diff.txt 2>&1");

    std::ifstream file(".git_staged_diff.txt");
    std::string result;

    if (file.is_open())
    {
        std::stringstream buffer;
        buffer << file.rdbuf();
        result = buffer.str();
        file.close();
        system("del .git_staged_diff.txt >nul 2>&1");
    }

    return result;
}

std::string GitChangeAnalyzer::GetRepositoryStructure()
{
    // Use git ls-tree for a clean structure
    system("git ls-tree -r --name-only HEAD > .git_structure.txt 2>&1");

    std::ifstream file(".git_structure.txt");
    std::string result;

    if (file.is_open())
    {
        std::stringstream buffer;
        buffer << file.rdbuf();
        result = buffer.str();
        file.close();
        system("del .git_structure.txt >nul 2>&1");
    }

    return result;
}

std::vector<std::string> GitChangeAnalyzer::GetConflicts()
{
    std::vector<std::string> files;
    system("git diff --name-only --diff-filter=U > .git_conflicts.txt 2>&1");

    std::ifstream file(".git_conflicts.txt");
    if (file.is_open())
    {
        std::string line;
        while (std::getline(file, line))
        {
            if (!line.empty() && line != " ")
            {
                files.push_back(line);
            }
        }
        file.close();
        system("del .git_conflicts.txt >nul 2>&1");
    }

    return files;
}

std::string GitChangeAnalyzer::GetConflictedContent(const std::string& file_path)
{
    std::ifstream file(file_path);
    std::string result;

    if (file.is_open())
    {
        std::stringstream buffer;
        buffer << file.rdbuf();
        result = buffer.str();
        file.close();
    }

    return result;
}
