#include "core/Index.h"
#include "utils/FileUtils.h"
#include "utils/HashUtils.h"
#include <fstream>
#include <algorithm>
#include <cstring>

namespace cpp_git {

Index::Index() : version_(INDEX_VERSION), entry_count_(0) {}

bool Index::load(const std::string& path) {
    try {
        std::ifstream file(path, std::ios::binary);
        if (!file.is_open()) {
            return false;
        }
        
        if (!read_header(file)) {
            return false;
        }
        
        if (!read_entries(file)) {
            return false;
        }
        
        // TODO: Read extensions and verify hash
        
        return true;
    } catch (...) {
        return false;
    }
}

bool Index::save(const std::string& path) const {
    try {
        std::ofstream file(path, std::ios::binary);
        if (!file.is_open()) {
            return false;
        }
        
        if (!write_header(file)) {
            return false;
        }
        
        if (!write_entries(file)) {
            return false;
        }
        
        // TODO: Write extensions and hash
        
        return true;
    } catch (...) {
        return false;
    }
}

void Index::add_entry(const IndexEntry& entry) {
    entries_[entry.file_path] = entry;
    entry_count_ = entries_.size();
}

void Index::remove_entry(const std::string& file_path) {
    auto it = entries_.find(file_path);
    if (it != entries_.end()) {
        entries_.erase(it);
        entry_count_ = entries_.size();
    }
}

bool Index::has_entry(const std::string& file_path) const {
    return entries_.find(file_path) != entries_.end();
}

const IndexEntry* Index::get_entry(const std::string& file_path) const {
    auto it = entries_.find(file_path);
    return (it != entries_.end()) ? &it->second : nullptr;
}

void Index::clear() {
    entries_.clear();
    entry_count_ = 0;
}

bool Index::stage_file(const std::string& file_path, const std::string& hash) {
    try {
        IndexEntry entry;
        entry.file_path = file_path;
        entry.hash = hash;
        entry.name = FileUtils::get_file_name(file_path);
        entry.mode = "100644"; // Regular file mode
        entry.file_size = FileUtils::get_file_size(file_path);
        entry.sha1_hash = hash;
        
        // Set timestamps
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        entry.ctime_seconds = static_cast<uint32_t>(time_t);
        entry.mtime_seconds = static_cast<uint32_t>(time_t);
        entry.ctime_nanoseconds = 0;
        entry.mtime_nanoseconds = 0;
        
        // Set other fields
        entry.dev = 0;
        entry.ino = 0;
        entry.mode_32 = 0x81a4; // 100644 in octal
        entry.uid = 0;
        entry.gid = 0;
        entry.flags = static_cast<uint16_t>(file_path.length());
        entry.extended_flags = "";
        
        add_entry(entry);
        return true;
    } catch (...) {
        return false;
    }
}

bool Index::unstage_file(const std::string& file_path) {
    remove_entry(file_path);
    return true;
}

std::vector<std::string> Index::get_staged_files() const {
    std::vector<std::string> files;
    for (const auto& [path, entry] : entries_) {
        files.push_back(path);
    }
    return files;
}

std::vector<std::string> Index::get_modified_files(const std::string& worktree_path) const {
    // TODO: Implement modified files detection
    return {};
}

std::vector<std::string> Index::get_untracked_files(const std::string& worktree_path) const {
    // TODO: Implement untracked files detection
    return {};
}

bool Index::read_header(std::ifstream& file) {
    uint32_t signature;
    file.read(reinterpret_cast<char*>(&signature), sizeof(signature));
    
    if (signature != INDEX_SIGNATURE) {
        return false;
    }
    
    file.read(reinterpret_cast<char*>(&version_), sizeof(version_));
    file.read(reinterpret_cast<char*>(&entry_count_), sizeof(entry_count_));
    
    return true;
}

bool Index::write_header(std::ofstream& file) const {
    file.write(reinterpret_cast<const char*>(&INDEX_SIGNATURE), sizeof(INDEX_SIGNATURE));
    file.write(reinterpret_cast<const char*>(&version_), sizeof(version_));
    file.write(reinterpret_cast<const char*>(&entry_count_), sizeof(entry_count_));
    
    return true;
}

bool Index::read_entries(std::ifstream& file) {
    entries_.clear();
    
    for (uint32_t i = 0; i < entry_count_; ++i) {
        IndexEntry entry;
        
        // Read fixed-size fields
        file.read(reinterpret_cast<char*>(&entry.ctime_seconds), sizeof(entry.ctime_seconds));
        file.read(reinterpret_cast<char*>(&entry.ctime_nanoseconds), sizeof(entry.ctime_nanoseconds));
        file.read(reinterpret_cast<char*>(&entry.mtime_seconds), sizeof(entry.mtime_seconds));
        file.read(reinterpret_cast<char*>(&entry.mtime_nanoseconds), sizeof(entry.mtime_nanoseconds));
        file.read(reinterpret_cast<char*>(&entry.dev), sizeof(entry.dev));
        file.read(reinterpret_cast<char*>(&entry.ino), sizeof(entry.ino));
        file.read(reinterpret_cast<char*>(&entry.mode_32), sizeof(entry.mode_32));
        file.read(reinterpret_cast<char*>(&entry.uid), sizeof(entry.uid));
        file.read(reinterpret_cast<char*>(&entry.gid), sizeof(entry.gid));
        file.read(reinterpret_cast<char*>(&entry.file_size), sizeof(entry.file_size));
        
        // Read SHA-1 hash (20 bytes)
        char hash_buffer[20];
        file.read(hash_buffer, 20);
        entry.sha1_hash = HashUtils::bytes_to_hex(std::vector<uint8_t>(hash_buffer, hash_buffer + 20));
        
        // Read flags
        file.read(reinterpret_cast<char*>(&entry.flags), sizeof(entry.flags));
        
        // Read name (null-terminated)
        std::string name;
        char c;
        while (file.get(c) && c != '\0') {
            name += c;
        }
        entry.name = name;
        
        // Set file_path from name for now
        entry.file_path = name;
        entry.hash = entry.sha1_hash;
        
        entries_[entry.file_path] = entry;
    }
    
    return true;
}

bool Index::write_entries(std::ofstream& file) const {
    for (const auto& [path, entry] : entries_) {
        // Write fixed-size fields
        file.write(reinterpret_cast<const char*>(&entry.ctime_seconds), sizeof(entry.ctime_seconds));
        file.write(reinterpret_cast<const char*>(&entry.ctime_nanoseconds), sizeof(entry.ctime_nanoseconds));
        file.write(reinterpret_cast<const char*>(&entry.mtime_seconds), sizeof(entry.mtime_seconds));
        file.write(reinterpret_cast<const char*>(&entry.mtime_nanoseconds), sizeof(entry.mtime_nanoseconds));
        file.write(reinterpret_cast<const char*>(&entry.dev), sizeof(entry.dev));
        file.write(reinterpret_cast<const char*>(&entry.ino), sizeof(entry.ino));
        file.write(reinterpret_cast<const char*>(&entry.mode_32), sizeof(entry.mode_32));
        file.write(reinterpret_cast<const char*>(&entry.uid), sizeof(entry.uid));
        file.write(reinterpret_cast<const char*>(&entry.gid), sizeof(entry.gid));
        file.write(reinterpret_cast<const char*>(&entry.file_size), sizeof(entry.file_size));
        
        // Write SHA-1 hash
        auto hash_bytes = HashUtils::hex_to_bytes(entry.sha1_hash);
        file.write(reinterpret_cast<const char*>(hash_bytes.data()), hash_bytes.size());
        
        // Write flags
        file.write(reinterpret_cast<const char*>(&entry.flags), sizeof(entry.flags));
        
        // Write name (null-terminated)
        file.write(entry.name.c_str(), entry.name.length() + 1);
    }
    
    return true;
}

std::string Index::compute_index_hash() const {
    // TODO: Implement proper index hash computation
    return HashUtils::random_hash();
}

bool Index::verify_index_hash(const std::string& expected_hash) const {
    // TODO: Implement index hash verification
    return true;
}

} // namespace cpp_git 