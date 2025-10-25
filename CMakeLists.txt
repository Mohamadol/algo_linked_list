cmake_minimum_required(VERSION 3.10)
project(LinkedListPractice VERSION 1.0 LANGUAGES CXX)

# Use modern C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Enable all warnings for safety
if (MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -pedantic)
endif()

# Create executable
add_executable(test_singly_LL
    test_singly_LL.cpp
)

# Include current directory for header file
target_include_directories(test_singly_LL PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
