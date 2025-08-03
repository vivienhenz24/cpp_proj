#include <iostream>
#include <string>
#include <vector>
#include "commands/Command.h"
#include "core/GitRepository.h"
#include "utils/HashUtils.h"

using namespace cpp_git;

void print_usage(const std::string& program_name) {
    std::cout << "Usage: " << program_name << " <command> [<args>]\n\n";
    std::cout << "Available commands:\n";
    std::cout << "  init     Create a new Git repository\n";
    std::cout << "  add      Add file contents to the index\n";
    std::cout << "  commit   Record changes to the repository\n";
    std::cout << "  log      Show commit logs\n";
    std::cout << "  status   Show the working tree status\n";
    std::cout << "  checkout Switch branches or restore working tree files\n";
    std::cout << "  branch   List, create, or delete branches\n";
    std::cout << "  help     Show this help message\n\n";
    std::cout << "For more information on a specific command, use:\n";
    std::cout << "  " << program_name << " help <command>\n";
}

void print_version() {
    std::cout << "cpp-git version 1.0.0\n";
    std::cout << "A Git implementation written in C++\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        print_usage(argv[0]);
        return 1;
    }

    std::string command = argv[1];
    std::vector<std::string> args;
    
    // Convert command line arguments to vector
    for (int i = 2; i < argc; ++i) {
        args.push_back(argv[i]);
    }

    // Handle special commands
    if (command == "help") {
        if (args.empty()) {
            print_usage(argv[0]);
        } else {
            CommandDispatcher dispatcher;
            dispatcher.show_command_help(args[0]);
        }
        return 0;
    }

    if (command == "--version" || command == "-v") {
        print_version();
        return 0;
    }

    if (command == "--help" || command == "-h") {
        print_usage(argv[0]);
        return 0;
    }

    // Execute the command
    try {
        CommandDispatcher dispatcher;
        if (!dispatcher.execute_command(command, args)) {
            std::cerr << "Error: Unknown command '" << command << "'\n";
            std::cerr << "Use '" << argv[0] << " help' for usage information.\n";
            return 1;
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    } catch (...) {
        std::cerr << "Error: An unexpected error occurred" << std::endl;
        return 1;
    }

    return 0;
} 