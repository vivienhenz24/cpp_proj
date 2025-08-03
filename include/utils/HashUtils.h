#pragma once

#include <string>
#include <vector>
#include <array>

namespace cpp_git {

/**
 * @brief Utility functions for cryptographic operations
 */
class HashUtils {
public:
    // SHA-1 hashing
    static std::string sha1_hash(const std::string& data);
    static std::string sha1_hash(const std::vector<uint8_t>& data);
    
    // File hashing
    static std::string hash_file(const std::string& file_path);
    
    // Hash validation
    static bool is_valid_hash(const std::string& hash);
    static std::string normalize_hash(const std::string& hash);
    
    // Hash comparison
    static bool hash_starts_with(const std::string& hash, const std::string& prefix);
    
    // Utility functions
    static std::string bytes_to_hex(const std::vector<uint8_t>& bytes);
    static std::vector<uint8_t> hex_to_bytes(const std::string& hex);
    static std::string random_hash();

private:
    static constexpr size_t SHA1_DIGEST_SIZE = 20;
    using SHA1Digest = std::array<uint8_t, SHA1_DIGEST_SIZE>;
    
    static SHA1Digest compute_sha1(const std::vector<uint8_t>& data);
    static std::string digest_to_string(const SHA1Digest& digest);
};

/**
 * @brief File system utilities
 */
class FileUtils {
public:
    // File operations
    static bool file_exists(const std::string& path);
    static bool directory_exists(const std::string& path);
    static bool create_directory(const std::string& path);
    static bool create_directories(const std::string& path);
    
    // File reading/writing
    static std::string read_file(const std::string& path);
    static bool write_file(const std::string& path, const std::string& content);
    static std::vector<uint8_t> read_file_binary(const std::string& path);
    static bool write_file_binary(const std::string& path, const std::vector<uint8_t>& data);
    
    // File information
    static uint64_t get_file_size(const std::string& path);
    static std::string get_file_extension(const std::string& path);
    static std::string get_file_name(const std::string& path);
    static std::string get_directory(const std::string& path);
    
    // Path utilities
    static std::string join_paths(const std::string& path1, const std::string& path2);
    static std::string normalize_path(const std::string& path);
    static bool is_absolute_path(const std::string& path);
    static std::string get_relative_path(const std::string& base, const std::string& path);
    
    // Directory operations
    static std::vector<std::string> list_files(const std::string& directory);
    static std::vector<std::string> list_directories(const std::string& directory);
    static bool remove_file(const std::string& path);
    static bool remove_directory(const std::string& path);
    static bool copy_file(const std::string& source, const std::string& destination);
};

/**
 * @brief String utilities
 */
class StringUtils {
public:
    // String manipulation
    static std::vector<std::string> split(const std::string& str, char delimiter);
    static std::string join(const std::vector<std::string>& parts, const std::string& separator);
    static std::string trim(const std::string& str);
    static std::string to_lower(const std::string& str);
    static std::string to_upper(const std::string& str);
    
    // String validation
    static bool starts_with(const std::string& str, const std::string& prefix);
    static bool ends_with(const std::string& str, const std::string& suffix);
    static bool contains(const std::string& str, const std::string& substr);
    
    // String formatting
    static std::string format(const std::string& format, ...);
    static std::string escape_string(const std::string& str);
    static std::string unescape_string(const std::string& str);
};

} // namespace cpp_git 