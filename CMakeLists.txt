cmake_minimum_required(VERSION 3.16)
project(cpp_git VERSION 1.0.0)

# Set C++ standard
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Set build type if not specified
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

# Set compiler flags
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0 -Wall -Wextra -Wpedantic")
set(CMAKE_CXX_FLAGS_RELEASE "-O3 -DNDEBUG")

# Find packages
find_package(PkgConfig REQUIRED)

# Include directories
include_directories(include)

# Find source files
file(GLOB_RECURSE SOURCES 
    "src/*.cpp"
    "src/core/*.cpp"
    "src/commands/*.cpp"
    "src/utils/*.cpp"
    "src/objects/*.cpp"
)

file(GLOB_RECURSE HEADERS 
    "include/*.h"
    "include/*.hpp"
    "include/core/*.h"
    "include/core/*.hpp"
    "include/commands/*.h"
    "include/commands/*.hpp"
    "include/utils/*.h"
    "include/utils/*.hpp"
    "include/objects/*.h"
    "include/objects/*.hpp"
)

# Create main executable
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Set output directory
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# Enable testing
enable_testing()
find_package(GTest QUIET)

if(GTest_FOUND)
    # Find test files
    file(GLOB_RECURSE TEST_SOURCES "tests/*.cpp")
    
    if(TEST_SOURCES)
        # Create test executable
        add_executable(${PROJECT_NAME}_tests ${TEST_SOURCES} ${SOURCES})
        target_link_libraries(${PROJECT_NAME}_tests GTest::GTest GTest::Main)
        
        # Add tests
        add_test(NAME ${PROJECT_NAME}_tests COMMAND ${PROJECT_NAME}_tests)
        
        # Set test output directory
        set_target_properties(${PROJECT_NAME}_tests PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
        )
    endif()
endif()

# Print configuration info
message(STATUS "Project: ${PROJECT_NAME}")
message(STATUS "Version: ${PROJECT_VERSION}")
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")
message(STATUS "Testing enabled: ${GTest_FOUND}") 