#include "utils/HashUtils.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <random>
#include <algorithm>
#include <cctype>
#include <cstdarg>
#include <filesystem>

namespace cpp_git {

// HashUtils implementation
std::string HashUtils::sha1_hash(const std::string& data) {
    return sha1_hash(std::vector<uint8_t>(data.begin(), data.end()));
}

std::string HashUtils::sha1_hash(const std::vector<uint8_t>& data) {
    // TODO: Implement proper SHA-1 hashing
    // For now, return a simple hash based on the data
    std::hash<std::string> hasher;
    std::string data_str(data.begin(), data.end());
    size_t hash_value = hasher(data_str);
    
    std::ostringstream oss;
    oss << std::hex << std::setfill('0') << std::setw(40) << hash_value;
    return oss.str();
}

std::string HashUtils::hash_file(const std::string& file_path) {
    auto data = FileUtils::read_file_binary(file_path);
    return sha1_hash(data);
}

bool HashUtils::is_valid_hash(const std::string& hash) {
    if (hash.length() != 40) return false;
    return std::all_of(hash.begin(), hash.end(), ::isxdigit);
}

std::string HashUtils::normalize_hash(const std::string& hash) {
    std::string normalized = hash;
    std::transform(normalized.begin(), normalized.end(), normalized.begin(), ::tolower);
    return normalized;
}

bool HashUtils::hash_starts_with(const std::string& hash, const std::string& prefix) {
    if (prefix.length() > hash.length()) return false;
    return std::equal(prefix.begin(), prefix.end(), hash.begin(), 
                     [](char a, char b) { return std::tolower(a) == std::tolower(b); });
}

std::string HashUtils::bytes_to_hex(const std::vector<uint8_t>& bytes) {
    std::ostringstream oss;
    for (uint8_t byte : bytes) {
        oss << std::hex << std::setfill('0') << std::setw(2) << static_cast<int>(byte);
    }
    return oss.str();
}

std::vector<uint8_t> HashUtils::hex_to_bytes(const std::string& hex) {
    std::vector<uint8_t> bytes;
    for (size_t i = 0; i < hex.length(); i += 2) {
        std::string byte_string = hex.substr(i, 2);
        uint8_t byte = static_cast<uint8_t>(std::stoi(byte_string, nullptr, 16));
        bytes.push_back(byte);
    }
    return bytes;
}

std::string HashUtils::random_hash() {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, 15);
    
    std::ostringstream oss;
    for (int i = 0; i < 40; ++i) {
        oss << std::hex << dis(gen);
    }
    return oss.str();
}

// FileUtils implementation
bool FileUtils::file_exists(const std::string& path) {
    return std::filesystem::exists(path) && std::filesystem::is_regular_file(path);
}

bool FileUtils::directory_exists(const std::string& path) {
    return std::filesystem::exists(path) && std::filesystem::is_directory(path);
}

bool FileUtils::create_directory(const std::string& path) {
    try {
        return std::filesystem::create_directory(path);
    } catch (...) {
        return false;
    }
}

bool FileUtils::create_directories(const std::string& path) {
    try {
        return std::filesystem::create_directories(path);
    } catch (...) {
        return false;
    }
}

std::string FileUtils::read_file(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + path);
    }
    
    std::ostringstream oss;
    oss << file.rdbuf();
    return oss.str();
}

bool FileUtils::write_file(const std::string& path, const std::string& content) {
    try {
        std::ofstream file(path);
        if (!file.is_open()) return false;
        file << content;
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<uint8_t> FileUtils::read_file_binary(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + path);
    }
    
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    file.seekg(0, std::ios::beg);
    
    std::vector<uint8_t> data(size);
    file.read(reinterpret_cast<char*>(data.data()), size);
    return data;
}

bool FileUtils::write_file_binary(const std::string& path, const std::vector<uint8_t>& data) {
    try {
        std::ofstream file(path, std::ios::binary);
        if (!file.is_open()) return false;
        file.write(reinterpret_cast<const char*>(data.data()), data.size());
        return true;
    } catch (...) {
        return false;
    }
}

uint64_t FileUtils::get_file_size(const std::string& path) {
    try {
        return std::filesystem::file_size(path);
    } catch (...) {
        return 0;
    }
}

std::string FileUtils::get_file_extension(const std::string& path) {
    return std::filesystem::path(path).extension().string();
}

std::string FileUtils::get_file_name(const std::string& path) {
    return std::filesystem::path(path).filename().string();
}

std::string FileUtils::get_directory(const std::string& path) {
    return std::filesystem::path(path).parent_path().string();
}

std::string FileUtils::join_paths(const std::string& path1, const std::string& path2) {
    return (std::filesystem::path(path1) / path2).string();
}

std::string FileUtils::normalize_path(const std::string& path) {
    return std::filesystem::path(path).lexically_normal().string();
}

bool FileUtils::is_absolute_path(const std::string& path) {
    return std::filesystem::path(path).is_absolute();
}

std::string FileUtils::get_relative_path(const std::string& base, const std::string& path) {
    return std::filesystem::relative(path, base).string();
}

std::vector<std::string> FileUtils::list_files(const std::string& directory) {
    std::vector<std::string> files;
    try {
        for (const auto& entry : std::filesystem::directory_iterator(directory)) {
            if (entry.is_regular_file()) {
                files.push_back(entry.path().string());
            }
        }
    } catch (...) {
        // Return empty vector on error
    }
    return files;
}

std::vector<std::string> FileUtils::list_directories(const std::string& directory) {
    std::vector<std::string> dirs;
    try {
        for (const auto& entry : std::filesystem::directory_iterator(directory)) {
            if (entry.is_directory()) {
                dirs.push_back(entry.path().string());
            }
        }
    } catch (...) {
        // Return empty vector on error
    }
    return dirs;
}

bool FileUtils::remove_file(const std::string& path) {
    try {
        return std::filesystem::remove(path);
    } catch (...) {
        return false;
    }
}

bool FileUtils::remove_directory(const std::string& path) {
    try {
        return std::filesystem::remove_all(path) > 0;
    } catch (...) {
        return false;
    }
}

bool FileUtils::copy_file(const std::string& source, const std::string& destination) {
    try {
        std::filesystem::copy_file(source, destination);
        return true;
    } catch (...) {
        return false;
    }
}

// StringUtils implementation
std::vector<std::string> StringUtils::split(const std::string& str, char delimiter) {
    std::vector<std::string> result;
    std::stringstream ss(str);
    std::string item;
    
    while (std::getline(ss, item, delimiter)) {
        result.push_back(item);
    }
    
    return result;
}

std::string StringUtils::join(const std::vector<std::string>& parts, const std::string& separator) {
    std::ostringstream oss;
    for (size_t i = 0; i < parts.size(); ++i) {
        if (i > 0) oss << separator;
        oss << parts[i];
    }
    return oss.str();
}

std::string StringUtils::trim(const std::string& str) {
    size_t start = str.find_first_not_of(" \t\n\r");
    if (start == std::string::npos) return "";
    
    size_t end = str.find_last_not_of(" \t\n\r");
    return str.substr(start, end - start + 1);
}

std::string StringUtils::to_lower(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

std::string StringUtils::to_upper(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

bool StringUtils::starts_with(const std::string& str, const std::string& prefix) {
    if (prefix.length() > str.length()) return false;
    return str.substr(0, prefix.length()) == prefix;
}

bool StringUtils::ends_with(const std::string& str, const std::string& suffix) {
    if (suffix.length() > str.length()) return false;
    return str.substr(str.length() - suffix.length()) == suffix;
}

bool StringUtils::contains(const std::string& str, const std::string& substr) {
    return str.find(substr) != std::string::npos;
}

std::string StringUtils::format(const std::string& format, ...) {
    // Simple implementation - in a real project, you might want to use a proper formatting library
    return format; // TODO: Implement proper formatting
}

std::string StringUtils::escape_string(const std::string& str) {
    std::string result;
    for (char c : str) {
        switch (c) {
            case '\\': result += "\\\\"; break;
            case '\"': result += "\\\""; break;
            case '\n': result += "\\n"; break;
            case '\r': result += "\\r"; break;
            case '\t': result += "\\t"; break;
            default: result += c; break;
        }
    }
    return result;
}

std::string StringUtils::unescape_string(const std::string& str) {
    std::string result;
    for (size_t i = 0; i < str.length(); ++i) {
        if (str[i] == '\\' && i + 1 < str.length()) {
            switch (str[i + 1]) {
                case '\\': result += '\\'; break;
                case '\"': result += '\"'; break;
                case 'n': result += '\n'; break;
                case 'r': result += '\r'; break;
                case 't': result += '\t'; break;
                default: result += str[i + 1]; break;
            }
            ++i; // Skip the next character
        } else {
            result += str[i];
        }
    }
    return result;
}

} // namespace cpp_git 