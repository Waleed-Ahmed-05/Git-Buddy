#pragma once

#include <string>
#include <vector>

class GitChangeAnalyzer
{
public:
    // Get list of modified files (paths only)
    static std::vector<std::string> GetModifiedFiles();

    // Get list of staged files
    static std::vector<std::string> GetStagedFiles();

    // Get detailed diff for a specific file
    static std::string GetFileDiff(const std::string& file_path);

    // Get all file changes as a readable list
    static std::vector<std::string> GetFileChangesForAI();

    // Get commit history (last N commits)
    static std::vector<std::string> GetCommitHistory(int count = 5);

    // Get diff of a specific commit
    static std::string GetCommitDiff(const std::string& commit_hash);

    // Get diff of staged changes
    static std::string GetStagedDiff();

    // Get simplified repository structure
    static std::string GetRepositoryStructure();

    // Get list of files with merge conflicts
    static std::vector<std::string> GetConflicts();

    // Get conflicted content of a file
    static std::string GetConflictedContent(const std::string& file_path);
};
