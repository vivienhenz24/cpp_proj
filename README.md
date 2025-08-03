# C++ Git Implementation

A Git version control system implementation written in C++17. This project demonstrates how Git works internally by implementing the core Git objects and operations.

## Features

- **Git Objects**: Blob, Tree, Commit, and Tag objects
- **Repository Management**: Initialize and manage Git repositories
- **Staging Area**: Index management for staging files
- **Basic Commands**: init, add, commit, status, log, checkout, branch
- **Object Storage**: Content-addressable storage using SHA-1 hashing
- **Modern C++**: Uses C++17 features and modern design patterns

## Prerequisites

- CMake (version 3.16 or higher)
- A C++ compiler with C++17 support (GCC, Clang, or MSVC)
- Git (for comparison testing)

## Building the Project

### 1. Configure the project
```bash
cd build
cmake ..
```

### 2. Build the project
```bash
cmake --build .
```

### 3. Run the Git implementation
```bash
./bin/cpp_git --help
```

## Usage Examples

### Initialize a new repository
```bash
./bin/cpp_git init my_project
cd my_project
```

### Add files to staging
```bash
echo "Hello, World!" > hello.txt
./bin/cpp_git add hello.txt
```

### Commit changes
```bash
./bin/cpp_git commit -m "Initial commit"
```

### Check repository status
```bash
./bin/cpp_git status
```

### View commit history
```bash
./bin/cpp_git log
```

## Project Structure

```
cpp_git/
├── CMakeLists.txt              # CMake configuration
├── include/                    # Header files
│   ├── core/                   # Core Git functionality
│   │   ├── GitRepository.h     # Main repository class
│   │   └── Index.h             # Staging area management
│   ├── objects/                # Git objects
│   │   └── GitObject.h         # Blob, Tree, Commit, Tag
│   ├── commands/               # Git commands
│   │   └── Command.h           # Command interface and implementations
│   └── utils/                  # Utility functions
│       └── HashUtils.h         # Hashing, file, and string utilities
├── src/                        # Source files
│   ├── main.cpp                # Command-line interface
│   ├── core/                   # Core implementation
│   ├── objects/                # Object implementations
│   ├── commands/               # Command implementations
│   └── utils/                  # Utility implementations
├── tests/                      # Unit tests
└── README.md                   # This file
```

## Git Objects

### Blob
Represents file content. Stores the actual data of files in the repository.

### Tree
Represents directory structure. Contains references to blobs and other trees.

### Commit
Represents a snapshot of the repository at a point in time. Contains:
- Tree hash (root of the file tree)
- Parent commit hash
- Author and committer information
- Commit message
- Timestamp

### Tag
Represents a named reference to a commit (not yet implemented).

## Implementation Details

### Content-Addressable Storage
All Git objects are stored using their SHA-1 hash as the filename. Objects are stored in the `.git/objects/` directory with a two-level structure:
- First two characters of hash as directory name
- Remaining characters as filename

### Index (Staging Area)
The index is a binary file that tracks:
- File paths and their corresponding object hashes
- File metadata (timestamps, permissions, etc.)
- Staging status of files

### Repository Structure
```
.git/
├── objects/                    # Git objects (blobs, trees, commits)
│   ├── [0-9a-f][0-9a-f]/      # Two-level directory structure
│   └── ...
├── refs/                       # References (branches, tags)
│   ├── heads/                  # Branch references
│   └── tags/                   # Tag references
├── HEAD                        # Current branch reference
├── index                       # Staging area
└── config                      # Repository configuration
```

## Development Status

### Implemented
- ✅ Basic repository structure
- ✅ Git object serialization/deserialization
- ✅ Index (staging area) management
- ✅ Command-line interface
- ✅ Basic commands: init, add, commit, status
- ✅ Object storage and retrieval

### In Progress
- 🔄 Tree building from index
- 🔄 Commit history traversal
- 🔄 Working directory management

### Planned
- 📋 Checkout functionality
- 📋 Branch management
- 📋 Merge operations
- 📋 Remote repository support
- 📋 Proper SHA-1 implementation
- 📋 Compression (zlib)
- 📋 Tag support
- 📋 Unit tests

## Testing

### Unit Tests
```bash
cd build
cmake --build .
./bin/cpp_git_tests
```

### Manual Testing
Compare with real Git:
```bash
# Create test repository
mkdir test_repo && cd test_repo
git init
echo "test content" > test.txt
git add test.txt
git commit -m "test commit"

# Compare with cpp-git
./bin/cpp_git init test_repo2
cd test_repo2
echo "test content" > test.txt
./bin/cpp_git add test.txt
./bin/cpp_git commit -m "test commit"
```

## Contributing

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Add tests for new functionality
5. Submit a pull request

## Learning Resources

- [Git Internals](https://git-scm.com/book/en/v2/Git-Internals-Plumbing-and-Porcelain)
- [Git from the Bottom Up](https://jwiegley.github.io/git-from-the-bottom-up/)
- [Git Objects](https://git-scm.com/book/en/v2/Git-Internals-Git-Objects)

## License

This project is for educational purposes. Feel free to use and modify as needed.

## Acknowledgments

This implementation is inspired by the original Git version control system created by Linus Torvalds and the Git community. 