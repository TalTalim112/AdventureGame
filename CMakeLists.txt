# CMakeLists.txt - Build Configuration for Adventure Game
#
# This file tells CMake how to build our game.
# CMake is a build system that works cross-platform (Windows, Linux, Mac)

cmake_minimum_required(VERSION 3.10)

# Project name and version
project(AdventureGame VERSION 1.0)

# Use C++17 standard (modern C++ features)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)

# Include directory (where our .h header files are)
include_directories(include)

# Find SFML library
# SFML components we need: system, window, graphics
find_package(SFML 2.5 COMPONENTS system window graphics REQUIRED)

# Collect all source files
set(SOURCES
    src/main.cpp
    src/Player.cpp
    src/Collision.cpp
    src/TileMap.cpp
    src/Camera.cpp
    src/NPC.cpp
    src/DialogueUI.cpp
)

# Create the executable
add_executable(AdventureGame ${SOURCES})

# Link SFML libraries to our executable
target_link_libraries(AdventureGame sfml-system sfml-window sfml-graphics)

# On Windows, copy SFML DLLs to the build directory
if(WIN32)
    # Copy SFML DLLs to output directory for easy running
    foreach(LIB ${SFML_LIBRARIES})
        get_target_property(LIB_PATH ${LIB} LOCATION)
        file(COPY ${LIB_PATH} DESTINATION ${CMAKE_BINARY_DIR})
    endforeach()
endif()

# Print success message
message(STATUS "AdventureGame build configuration complete!")
message(STATUS "Source files: ${SOURCES}")
