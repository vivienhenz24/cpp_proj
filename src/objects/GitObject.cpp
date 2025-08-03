#include "objects/GitObject.h"
#include "utils/HashUtils.h"
#include "utils/FileUtils.h"
#include <sstream>
#include <iomanip>
#include <cstring>

namespace cpp_git {

// GitObject base class implementation
GitObject::GitObject(Type type) : type_(type) {}

std::string GitObject::get_hash() const {
    if (hash_.empty()) {
        update_hash();
    }
    return hash_;
}

std::unique_ptr<GitObject> GitObject::create_object(Type type) {
    switch (type) {
        case Type::BLOB:
            return std::make_unique<Blob>();
        case Type::TREE:
            return std::make_unique<Tree>();
        case Type::COMMIT:
            return std::make_unique<Commit>();
        case Type::TAG:
            // TODO: Implement Tag class
            throw std::runtime_error("Tag objects not yet implemented");
        default:
            throw std::runtime_error("Unknown object type");
    }
}

std::string GitObject::compute_hash(const std::string& data) {
    return HashUtils::sha1_hash(data);
}

std::string GitObject::type_to_string(Type type) {
    switch (type) {
        case Type::BLOB: return "blob";
        case Type::TREE: return "tree";
        case Type::COMMIT: return "commit";
        case Type::TAG: return "tag";
        default: return "unknown";
    }
}

GitObject::Type GitObject::string_to_type(const std::string& type_str) {
    if (type_str == "blob") return Type::BLOB;
    if (type_str == "tree") return Type::TREE;
    if (type_str == "commit") return Type::COMMIT;
    if (type_str == "tag") return Type::TAG;
    throw std::runtime_error("Unknown object type: " + type_str);
}

void GitObject::update_hash() {
    hash_ = compute_hash(serialize());
}

// Blob implementation
Blob::Blob() : GitObject(Type::BLOB) {}

Blob::Blob(const std::string& content) : GitObject(Type::BLOB), content_(content) {}

std::string Blob::serialize() const {
    return content_;
}

void Blob::deserialize(const std::string& data) {
    content_ = data;
    update_hash();
}

void Blob::set_content(const std::string& content) {
    content_ = content;
    update_hash();
}

// Tree implementation
Tree::Tree() : GitObject(Type::TREE) {}

std::string Tree::serialize() const {
    std::ostringstream oss;
    
    for (const auto& entry : entries_) {
        oss << entry.mode << " " << entry.name << "\0";
        // Convert hash from hex string to binary
        auto hash_bytes = HashUtils::hex_to_bytes(entry.hash);
        oss.write(reinterpret_cast<const char*>(hash_bytes.data()), hash_bytes.size());
    }
    
    return oss.str();
}

void Tree::deserialize(const std::string& data) {
    entries_.clear();
    
    size_t pos = 0;
    while (pos < data.size()) {
        Entry entry;
        
        // Find space separator
        size_t space_pos = data.find(' ', pos);
        if (space_pos == std::string::npos) break;
        
        entry.mode = data.substr(pos, space_pos - pos);
        pos = space_pos + 1;
        
        // Find null terminator
        size_t null_pos = data.find('\0', pos);
        if (null_pos == std::string::npos) break;
        
        entry.name = data.substr(pos, null_pos - pos);
        pos = null_pos + 1;
        
        // Read hash (20 bytes)
        if (pos + 20 > data.size()) break;
        
        std::vector<uint8_t> hash_bytes(data.begin() + pos, data.begin() + pos + 20);
        entry.hash = HashUtils::bytes_to_hex(hash_bytes);
        pos += 20;
        
        entries_.push_back(entry);
    }
    
    update_hash();
}

void Tree::add_entry(const std::string& mode, const std::string& name, const std::string& hash) {
    Entry entry;
    entry.mode = mode;
    entry.name = name;
    entry.hash = hash;
    entries_.push_back(entry);
    update_hash();
}

std::string Tree::find_entry_hash(const std::string& name) const {
    for (const auto& entry : entries_) {
        if (entry.name == name) {
            return entry.hash;
        }
    }
    return "";
}

// Commit implementation
Commit::Commit() : GitObject(Type::COMMIT) {}

std::string Commit::serialize() const {
    std::ostringstream oss;
    
    oss << "tree " << tree_hash_ << "\n";
    if (!parent_hash_.empty()) {
        oss << "parent " << parent_hash_ << "\n";
    }
    oss << "author " << author_ << " " << timestamp_ << "\n";
    oss << "committer " << committer_ << " " << timestamp_ << "\n";
    oss << "\n";
    oss << message_;
    
    return oss.str();
}

void Commit::deserialize(const std::string& data) {
    std::istringstream iss(data);
    std::string line;
    
    while (std::getline(iss, line)) {
        if (line.empty()) {
            // Empty line separates headers from message
            break;
        }
        
        if (line.substr(0, 5) == "tree ") {
            tree_hash_ = line.substr(5);
        } else if (line.substr(0, 7) == "parent ") {
            parent_hash_ = line.substr(7);
        } else if (line.substr(0, 7) == "author ") {
            author_ = line.substr(7);
        } else if (line.substr(0, 10) == "committer ") {
            committer_ = line.substr(10);
        }
    }
    
    // Read the rest as the commit message
    std::string message;
    while (std::getline(iss, line)) {
        if (!message.empty()) message += "\n";
        message += line;
    }
    message_ = message;
    
    update_hash();
}

} // namespace cpp_git 