#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>

namespace cpp_git {

class GitRepository;

/**
 * @brief Base interface for all Git commands
 */
class Command {
public:
    virtual ~Command() = default;
    
    virtual bool execute(const std::vector<std::string>& args) = 0;
    virtual std::string get_help() const = 0;
    virtual std::string get_name() const = 0;
};

/**
 * @brief Git init command - creates a new repository
 */
class InitCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "init"; }
};

/**
 * @brief Git add command - stages files for commit
 */
class AddCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "add"; }
};

/**
 * @brief Git commit command - creates a new commit
 */
class CommitCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "commit"; }
};

/**
 * @brief Git log command - shows commit history
 */
class LogCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "log"; }
};

/**
 * @brief Git status command - shows repository status
 */
class StatusCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "status"; }
};

/**
 * @brief Git checkout command - switches branches or restores files
 */
class CheckoutCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "checkout"; }
};

/**
 * @brief Git branch command - manages branches
 */
class BranchCommand : public Command {
public:
    bool execute(const std::vector<std::string>& args) override;
    std::string get_help() const override;
    std::string get_name() const override { return "branch"; }
};

/**
 * @brief Command factory and dispatcher
 */
class CommandDispatcher {
public:
    CommandDispatcher();
    ~CommandDispatcher() = default;
    
    bool execute_command(const std::string& command_name, const std::vector<std::string>& args);
    void show_help() const;
    void show_command_help(const std::string& command_name) const;
    
private:
    std::unordered_map<std::string, std::unique_ptr<Command>> commands_;
    
    void register_commands();
};

} // namespace cpp_git 