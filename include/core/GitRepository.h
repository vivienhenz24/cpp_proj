#pragma once

#include <string>
#include <memory>
#include <unordered_map>
#include <vector>

namespace cpp_git {

class GitObject;
class Index;
class Commit;
class Tree;
class Blob;

/**
 * @brief Main repository class that manages Git operations
 * 
 * This class represents a Git repository and provides the core functionality
 * for version control operations like init, add, commit, checkout, etc.
 */
class GitRepository {
public:
    explicit GitRepository(const std::string& path);
    ~GitRepository() = default;

    // Repository management
    static bool init(const std::string& path);
    static std::unique_ptr<GitRepository> open(const std::string& path);
    
    // Core Git operations
    bool add(const std::string& file_path);
    bool commit(const std::string& message, const std::string& author = "");
    bool checkout(const std::string& commit_hash);
    bool log();
    bool status();
    
    // Object management
    std::string write_object(std::unique_ptr<GitObject> object);
    std::unique_ptr<GitObject> read_object(const std::string& hash);
    
    // Working directory operations
    bool update_working_directory();
    bool stage_file(const std::string& file_path);
    bool unstage_file(const std::string& file_path);

private:
    std::string worktree_path_;
    std::string git_dir_;
    std::unique_ptr<Index> index_;
    
    // Helper methods
    std::string get_object_path(const std::string& hash);
    bool create_directories();
    std::string compute_file_hash(const std::string& file_path);
    std::vector<std::string> get_modified_files();
    std::vector<std::string> get_staged_files();
    std::vector<std::string> get_untracked_files();
};

} // namespace cpp_git 