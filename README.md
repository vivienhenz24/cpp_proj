# C++ Project

A modern C++ project setup using CMake build system.

## Prerequisites

- CMake (version 3.16 or higher)
- A C++ compiler with C++17 support (GCC, Clang, or MSVC)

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

Or if you're using Make:
```bash
make
```

### 3. Run the executable
```bash
./bin/cpp_proj
```

## Project Structure

```
cpp_proj/
├── CMakeLists.txt      # CMake configuration
├── src/                # Source files
│   └── main.cpp        # Main entry point
├── build/              # Build directory (generated)
└── README.md           # This file
```

## Development

### Adding new source files
1. Place your `.cpp` files in the `src/` directory
2. Place your header files (`.h` or `.hpp`) in the `src/` directory
3. The CMakeLists.txt will automatically find and include them

### Build configurations
- **Debug**: `cmake -DCMAKE_BUILD_TYPE=Debug ..`
- **Release**: `cmake -DCMAKE_BUILD_TYPE=Release ..` (default)

### Clean build
```bash
rm -rf build/*
cd build
cmake ..
cmake --build .
```

## Features

- C++17 standard
- Automatic source file discovery
- Debug and Release build configurations
- Proper include paths setup
- Organized build output

## IDE Integration

### VS Code
Install the following extensions:
- C/C++ (Microsoft)
- CMake Tools (Microsoft)

### CLion
Open the project directory and CLion will automatically detect the CMakeLists.txt file.

## Troubleshooting

### Common Issues

1. **CMake not found**: Install CMake from https://cmake.org/download/
2. **Compiler not found**: Ensure you have a C++17 compatible compiler installed
3. **Permission denied**: Make sure the build directory is writable

### Getting Help
- Check that all prerequisites are installed
- Verify your compiler supports C++17
- Ensure you're running commands from the correct directory 