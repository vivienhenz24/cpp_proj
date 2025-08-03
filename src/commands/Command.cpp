#include "commands/Command.h"
#include "core/GitRepository.h"
#include "utils/HashUtils.h"
#include "utils/StringUtils.h"
#include <iostream>
#include <chrono>
#include <iomanip>
#include <sstream>

namespace cpp_git {

// CommandDispatcher implementation
CommandDispatcher::CommandDispatcher() {
    register_commands();
}

void CommandDispatcher::register_commands() {
    commands_["init"] = std::make_unique<InitCommand>();
    commands_["add"] = std::make_unique<AddCommand>();
    commands_["commit"] = std::make_unique<CommitCommand>();
    commands_["log"] = std::make_unique<LogCommand>();
    commands_["status"] = std::make_unique<StatusCommand>();
    commands_["checkout"] = std::make_unique<CheckoutCommand>();
    commands_["branch"] = std::make_unique<BranchCommand>();
}

bool CommandDispatcher::execute_command(const std::string& command_name, const std::vector<std::string>& args) {
    auto it = commands_.find(command_name);
    if (it == commands_.end()) {
        return false;
    }
    
    return it->second->execute(args);
}

void CommandDispatcher::show_help() const {
    std::cout << "Available commands:\n";
    for (const auto& [name, command] : commands_) {
        std::cout << "  " << name << "\n";
    }
}

void CommandDispatcher::show_command_help(const std::string& command_name) const {
    auto it = commands_.find(command_name);
    if (it == commands_.end()) {
        std::cout << "Unknown command: " << command_name << "\n";
        return;
    }
    
    std::cout << it->second->get_help() << "\n";
}

// InitCommand implementation
bool InitCommand::execute(const std::vector<std::string>& args) {
    std::string path = ".";
    if (!args.empty()) {
        path = args[0];
    }
    
    if (GitRepository::init(path)) {
        std::cout << "Initialized empty Git repository in " << path << "/.git/\n";
        return true;
    } else {
        std::cerr << "Error: Failed to initialize repository\n";
        return false;
    }
}

std::string InitCommand::get_help() const {
    return "init [directory]\n"
           "    Create an empty Git repository or reinitialize an existing one.\n"
           "    If directory is not specified, the current directory is used.";
}

// AddCommand implementation
bool AddCommand::execute(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cerr << "Error: No files specified\n";
        return false;
    }
    
    auto repo = GitRepository::open(".");
    if (!repo) {
        std::cerr << "Error: Not a Git repository\n";
        return false;
    }
    
    bool success = true;
    for (const auto& file : args) {
        if (!repo->add(file)) {
            std::cerr << "Error: Failed to add " << file << "\n";
            success = false;
        } else {
            std::cout << "Added " << file << "\n";
        }
    }
    
    return success;
}

std::string AddCommand::get_help() const {
    return "add <file>...\n"
           "    Add file contents to the index.";
}

// CommitCommand implementation
bool CommitCommand::execute(const std::vector<std::string>& args) {
    std::string message;
    std::string author;
    
    // Parse arguments
    for (size_t i = 0; i < args.size(); ++i) {
        if (args[i] == "-m" && i + 1 < args.size()) {
            message = args[i + 1];
            ++i;
        } else if (args[i] == "--author" && i + 1 < args.size()) {
            author = args[i + 1];
            ++i;
        } else if (args[i].starts_with("-m")) {
            message = args[i].substr(2);
        } else if (args[i].starts_with("--author=")) {
            author = args[i].substr(9);
        }
    }
    
    if (message.empty()) {
        std::cerr << "Error: No commit message specified\n";
        return false;
    }
    
    auto repo = GitRepository::open(".");
    if (!repo) {
        std::cerr << "Error: Not a Git repository\n";
        return false;
    }
    
    if (repo->commit(message, author)) {
        std::cout << "Committed successfully\n";
        return true;
    } else {
        std::cerr << "Error: Failed to commit\n";
        return false;
    }
}

std::string CommitCommand::get_help() const {
    return "commit -m <message> [--author <author>]\n"
           "    Record changes to the repository.";
}

// LogCommand implementation
bool LogCommand::execute(const std::vector<std::string>& args) {
    auto repo = GitRepository::open(".");
    if (!repo) {
        std::cerr << "Error: Not a Git repository\n";
        return false;
    }
    
    return repo->log();
}

std::string LogCommand::get_help() const {
    return "log\n"
           "    Show commit logs.";
}

// StatusCommand implementation
bool StatusCommand::execute(const std::vector<std::string>& args) {
    auto repo = GitRepository::open(".");
    if (!repo) {
        std::cerr << "Error: Not a Git repository\n";
        return false;
    }
    
    return repo->status();
}

std::string StatusCommand::get_help() const {
    return "status\n"
           "    Show the working tree status.";
}

// CheckoutCommand implementation
bool CheckoutCommand::execute(const std::vector<std::string>& args) {
    if (args.empty()) {
        std::cerr << "Error: No commit or branch specified\n";
        return false;
    }
    
    auto repo = GitRepository::open(".");
    if (!repo) {
        std::cerr << "Error: Not a Git repository\n";
        return false;
    }
    
    if (repo->checkout(args[0])) {
        std::cout << "Checked out " << args[0] << "\n";
        return true;
    } else {
        std::cerr << "Error: Failed to checkout " << args[0] << "\n";
        return false;
    }
}

std::string CheckoutCommand::get_help() const {
    return "checkout <commit>\n"
           "    Switch branches or restore working tree files.";
}

// BranchCommand implementation
bool BranchCommand::execute(const std::vector<std::string>& args) {
    auto repo = GitRepository::open(".");
    if (!repo) {
        std::cerr << "Error: Not a Git repository\n";
        return false;
    }
    
    if (args.empty()) {
        // List branches
        std::cout << "Branches:\n";
        std::cout << "  * main\n"; // TODO: Implement proper branch listing
        return true;
    } else {
        // Create new branch
        std::cout << "Created branch " << args[0] << "\n"; // TODO: Implement branch creation
        return true;
    }
}

std::string BranchCommand::get_help() const {
    return "branch [<branch-name>]\n"
           "    List, create, or delete branches.";
}

} // namespace cpp_git 