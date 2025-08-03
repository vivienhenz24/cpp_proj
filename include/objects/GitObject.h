#pragma once

#include <string>
#include <vector>
#include <memory>

namespace cpp_git {

/**
 * @brief Base class for all Git objects
 * 
 * Git has four main object types:
 * - Blob: represents file content
 * - Tree: represents directory structure
 * - Commit: represents a snapshot of the repository
 * - Tag: represents a named reference to a commit
 */
class GitObject {
public:
    enum class Type {
        BLOB,
        TREE,
        COMMIT,
        TAG
    };

    explicit GitObject(Type type);
    virtual ~GitObject() = default;

    // Object serialization
    virtual std::string serialize() const = 0;
    virtual void deserialize(const std::string& data) = 0;
    
    // Object identification
    std::string get_hash() const;
    Type get_type() const { return type_; }
    
    // Factory method for creating objects
    static std::unique_ptr<GitObject> create_object(Type type);
    
    // Utility methods
    static std::string compute_hash(const std::string& data);
    static std::string type_to_string(Type type);
    static Type string_to_type(const std::string& type_str);

protected:
    Type type_;
    std::string hash_;
    
    void update_hash();
};

/**
 * @brief Represents file content in Git
 */
class Blob : public GitObject {
public:
    Blob();
    explicit Blob(const std::string& content);
    
    std::string serialize() const override;
    void deserialize(const std::string& data) override;
    
    const std::string& get_content() const { return content_; }
    void set_content(const std::string& content);

private:
    std::string content_;
};

/**
 * @brief Represents directory structure in Git
 */
class Tree : public GitObject {
public:
    struct Entry {
        std::string mode;
        std::string name;
        std::string hash;
    };

    Tree();
    
    std::string serialize() const override;
    void deserialize(const std::string& data) override;
    
    void add_entry(const std::string& mode, const std::string& name, const std::string& hash);
    const std::vector<Entry>& get_entries() const { return entries_; }
    
    // Helper methods
    std::string find_entry_hash(const std::string& name) const;

private:
    std::vector<Entry> entries_;
};

/**
 * @brief Represents a commit snapshot in Git
 */
class Commit : public GitObject {
public:
    Commit();
    
    std::string serialize() const override;
    void deserialize(const std::string& data) override;
    
    // Commit metadata
    void set_tree_hash(const std::string& hash) { tree_hash_ = hash; }
    void set_parent_hash(const std::string& hash) { parent_hash_ = hash; }
    void set_author(const std::string& author) { author_ = author; }
    void set_committer(const std::string& committer) { committer_ = committer; }
    void set_message(const std::string& message) { message_ = message; }
    void set_timestamp(const std::string& timestamp) { timestamp_ = timestamp; }
    
    const std::string& get_tree_hash() const { return tree_hash_; }
    const std::string& get_parent_hash() const { return parent_hash_; }
    const std::string& get_author() const { return author_; }
    const std::string& get_committer() const { return committer_; }
    const std::string& get_message() const { return message_; }
    const std::string& get_timestamp() const { return timestamp_; }

private:
    std::string tree_hash_;
    std::string parent_hash_;
    std::string author_;
    std::string committer_;
    std::string message_;
    std::string timestamp_;
};

} // namespace cpp_git 