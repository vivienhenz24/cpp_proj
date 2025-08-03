#include "core/GitRepository.h"
#include "core/Index.h"
#include "objects/GitObject.h"
#include "utils/FileUtils.h"
#include "utils/HashUtils.h"
#include "utils/StringUtils.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <chrono>
#include <iomanip>

namespace cpp_git {

GitRepository::GitRepository(const std::string& path) 
    : worktree_path_(FileUtils::normalize_path(path))
    , git_dir_(FileUtils::join_paths(worktree_path_, ".git")) {
    
    index_ = std::make_unique<Index>();
    
    // Try to load existing index
    std::string index_path = FileUtils::join_paths(git_dir_, "index");
    if (FileUtils::file_exists(index_path)) {
        index_->load(index_path);
    }
}

bool GitRepository::init(const std::string& path) {
    try {
        std::string normalized_path = FileUtils::normalize_path(path);
        std::string git_dir = FileUtils::join_paths(normalized_path, ".git");
        
        // Create .git directory structure
        if (!FileUtils::create_directories(git_dir)) {
            return false;
        }
        
        // Create subdirectories
        std::vector<std::string> subdirs = {"objects", "refs", "refs/heads", "refs/tags"};
        for (const auto& subdir : subdirs) {
            std::string full_path = FileUtils::join_paths(git_dir, subdir);
            if (!FileUtils::create_directory(full_path)) {
                return false;
            }
        }
        
        // Create HEAD file
        std::string head_path = FileUtils::join_paths(git_dir, "HEAD");
        std::string head_content = "ref: refs/heads/main\n";
        if (!FileUtils::write_file(head_path, head_content)) {
            return false;
        }
        
        // Create config file
        std::string config_path = FileUtils::join_paths(git_dir, "config");
        std::string config_content = "[core]\n"
                                   "    repositoryformatversion = 0\n"
                                   "    filemode = true\n"
                                   "    bare = false\n";
        if (!FileUtils::write_file(config_path, config_content)) {
            return false;
        }
        
        // Create description file
        std::string desc_path = FileUtils::join_paths(git_dir, "description");
        std::string desc_content = "Unnamed repository; edit this file 'description' to name the repository.\n";
        if (!FileUtils::write_file(desc_path, desc_content)) {
            return false;
        }
        
        return true;
    } catch (...) {
        return false;
    }
}

std::unique_ptr<GitRepository> GitRepository::open(const std::string& path) {
    std::string normalized_path = FileUtils::normalize_path(path);
    std::string git_dir = FileUtils::join_paths(normalized_path, ".git");
    
    if (!FileUtils::directory_exists(git_dir)) {
        return nullptr;
    }
    
    return std::make_unique<GitRepository>(normalized_path);
}

bool GitRepository::add(const std::string& file_path) {
    try {
        std::string full_path = FileUtils::join_paths(worktree_path_, file_path);
        
        if (!FileUtils::file_exists(full_path)) {
            std::cerr << "Error: File " << file_path << " does not exist\n";
            return false;
        }
        
        // Read file content and create blob
        std::string content = FileUtils::read_file(full_path);
        auto blob = std::make_unique<Blob>(content);
        
        // Write blob to objects
        std::string hash = write_object(std::move(blob));
        
        // Add to index
        if (!index_->stage_file(file_path, hash)) {
            return false;
        }
        
        // Save index
        std::string index_path = FileUtils::join_paths(git_dir_, "index");
        return index_->save(index_path);
        
    } catch (const std::exception& e) {
        std::cerr << "Error adding file: " << e.what() << "\n";
        return false;
    }
}

bool GitRepository::commit(const std::string& message, const std::string& author) {
    try {
        if (index_->is_empty()) {
            std::cerr << "Error: No changes to commit\n";
            return false;
        }
        
        // Create tree from index
        auto tree = std::make_unique<Tree>();
        // TODO: Build tree from index entries
        
        // Write tree
        std::string tree_hash = write_object(std::move(tree));
        
        // Create commit
        auto commit = std::make_unique<Commit>();
        commit->set_tree_hash(tree_hash);
        
        // Set parent commit (TODO: read from HEAD)
        // commit->set_parent_hash(parent_hash);
        
        // Set author and committer
        std::string author_info = author.empty() ? "Unknown <unknown@example.com>" : author;
        commit->set_author(author_info);
        commit->set_committer(author_info);
        
        // Set timestamp
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        std::ostringstream oss;
        oss << time_t;
        commit->set_timestamp(oss.str());
        
        // Set message
        commit->set_message(message);
        
        // Write commit
        std::string commit_hash = write_object(std::move(commit));
        
        // Update HEAD
        std::string head_path = FileUtils::join_paths(git_dir_, "HEAD");
        std::string head_content = "ref: refs/heads/main\n";
        if (!FileUtils::write_file(head_path, head_content)) {
            return false;
        }
        
        // Update refs/heads/main
        std::string ref_path = FileUtils::join_paths(git_dir_, "refs/heads/main");
        if (!FileUtils::write_file(ref_path, commit_hash + "\n")) {
            return false;
        }
        
        std::cout << "[" << commit_hash.substr(0, 7) << "] " << message << "\n";
        return true;
        
    } catch (const std::exception& e) {
        std::cerr << "Error committing: " << e.what() << "\n";
        return false;
    }
}

bool GitRepository::checkout(const std::string& commit_hash) {
    // TODO: Implement checkout
    std::cout << "Checkout not yet implemented\n";
    return false;
}

bool GitRepository::log() {
    // TODO: Implement log
    std::cout << "Log not yet implemented\n";
    return true;
}

bool GitRepository::status() {
    try {
        std::cout << "On branch main\n";
        
        // Get staged files
        auto staged_files = index_->get_staged_files();
        if (!staged_files.empty()) {
            std::cout << "\nChanges to be committed:\n";
            for (const auto& file : staged_files) {
                std::cout << "  modified: " << file << "\n";
            }
        }
        
        // Get modified files
        auto modified_files = get_modified_files();
        if (!modified_files.empty()) {
            std::cout << "\nChanges not staged for commit:\n";
            for (const auto& file : modified_files) {
                std::cout << "  modified: " << file << "\n";
            }
        }
        
        // Get untracked files
        auto untracked_files = get_untracked_files();
        if (!untracked_files.empty()) {
            std::cout << "\nUntracked files:\n";
            for (const auto& file : untracked_files) {
                std::cout << "  " << file << "\n";
            }
        }
        
        if (staged_files.empty() && modified_files.empty() && untracked_files.empty()) {
            std::cout << "nothing to commit, working tree clean\n";
        }
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error getting status: " << e.what() << "\n";
        return false;
    }
}

std::string GitRepository::write_object(std::unique_ptr<GitObject> object) {
    std::string data = object->serialize();
    std::string hash = object->get_hash();
    
    // Create object directory
    std::string object_dir = FileUtils::join_paths(git_dir_, "objects", hash.substr(0, 2));
    if (!FileUtils::create_directories(object_dir)) {
        throw std::runtime_error("Failed to create object directory");
    }
    
    // Write object file
    std::string object_path = FileUtils::join_paths(object_dir, hash.substr(2));
    if (!FileUtils::write_file_binary(object_path, std::vector<uint8_t>(data.begin(), data.end()))) {
        throw std::runtime_error("Failed to write object file");
    }
    
    return hash;
}

std::unique_ptr<GitObject> GitRepository::read_object(const std::string& hash) {
    // TODO: Implement object reading
    throw std::runtime_error("Object reading not yet implemented");
}

std::string GitRepository::get_object_path(const std::string& hash) {
    return FileUtils::join_paths(git_dir_, "objects", hash.substr(0, 2), hash.substr(2));
}

bool GitRepository::create_directories() {
    // TODO: Implement directory creation
    return true;
}

std::string GitRepository::compute_file_hash(const std::string& file_path) {
    return HashUtils::hash_file(file_path);
}

std::vector<std::string> GitRepository::get_modified_files() {
    // TODO: Implement modified files detection
    return {};
}

std::vector<std::string> GitRepository::get_staged_files() {
    return index_->get_staged_files();
}

std::vector<std::string> GitRepository::get_untracked_files() {
    // TODO: Implement untracked files detection
    return {};
}

bool GitRepository::update_working_directory() {
    // TODO: Implement working directory update
    return true;
}

bool GitRepository::stage_file(const std::string& file_path) {
    return add(file_path);
}

bool GitRepository::unstage_file(const std::string& file_path) {
    // TODO: Implement unstage
    return false;
}

} // namespace cpp_git 