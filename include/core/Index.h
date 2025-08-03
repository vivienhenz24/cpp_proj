#pragma once

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>

namespace cpp_git {

/**
 * @brief Represents a file entry in the Git index
 */
struct IndexEntry {
    std::string file_path;
    std::string hash;
    std::string mode;
    std::string name;
    uint32_t ctime_seconds;
    uint32_t ctime_nanoseconds;
    uint32_t mtime_seconds;
    uint32_t mtime_nanoseconds;
    uint32_t dev;
    uint32_t ino;
    uint32_t mode_32;
    uint32_t uid;
    uint32_t gid;
    uint32_t file_size;
    std::string sha1_hash;
    uint16_t flags;
    std::string extended_flags;
};

/**
 * @brief Git index/staging area
 * 
 * The index is a binary file that contains:
 * - A header with signature, version, and number of entries
 * - A list of index entries (one per file)
 * - Extensions (optional)
 * - A SHA-1 hash of the index content
 */
class Index {
public:
    Index();
    ~Index() = default;

    // Index file operations
    bool load(const std::string& path);
    bool save(const std::string& path) const;
    
    // Entry management
    void add_entry(const IndexEntry& entry);
    void remove_entry(const std::string& file_path);
    bool has_entry(const std::string& file_path) const;
    const IndexEntry* get_entry(const std::string& file_path) const;
    
    // Index state
    void clear();
    size_t size() const { return entries_.size(); }
    bool is_empty() const { return entries_.empty(); }
    
    // File operations
    bool stage_file(const std::string& file_path, const std::string& hash);
    bool unstage_file(const std::string& file_path);
    
    // Utility methods
    std::vector<std::string> get_staged_files() const;
    std::vector<std::string> get_modified_files(const std::string& worktree_path) const;
    std::vector<std::string> get_untracked_files(const std::string& worktree_path) const;

private:
    static const uint32_t INDEX_SIGNATURE = 0x44495243; // "DIRC"
    static const uint32_t INDEX_VERSION = 2;
    
    uint32_t version_;
    uint32_t entry_count_;
    std::unordered_map<std::string, IndexEntry> entries_;
    
    // Helper methods
    bool read_header(std::ifstream& file);
    bool write_header(std::ofstream& file) const;
    bool read_entries(std::ifstream& file);
    bool write_entries(std::ofstream& file) const;
    std::string compute_index_hash() const;
    bool verify_index_hash(const std::string& expected_hash) const;
};

} // namespace cpp_git 