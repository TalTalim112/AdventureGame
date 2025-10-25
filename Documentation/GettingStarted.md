# Getting Started - Developer Guide

## Welcome!

This guide will help you set up the development environment and start contributing to the Adventure Game project. Whether you're new to C++, SFML, or game development, this guide will walk you through everything step-by-step.

## Table of Contents

1. [Prerequisites](#prerequisites)
2. [Installing SFML](#installing-sfml)
3. [Building the Game](#building-the-game)
4. [Project Structure](#project-structure)
5. [Your First Change](#your-first-change)
6. [Development Workflow](#development-workflow)
7. [Debugging](#debugging)
8. [Next Steps](#next-steps)

## Prerequisites

### Required Knowledge

**Minimum**:
- Basic C++ syntax (variables, functions, classes)
- Command line basics (cd, ls, running programs)
- Text editor usage

**Helpful** (but not required):
- Git basics
- CMake or Makefiles
- Object-oriented programming

### Required Software

**Essential**:
- C++ compiler (g++, clang, or MSVC)
- SFML library (2.5+)
- Text editor or IDE

**Recommended**:
- Git for version control
- VSCode or similar IDE
- CMake (3.10+)

## Installing SFML

SFML (Simple and Fast Multimedia Library) is our game framework. Here's how to install it on different platforms.

### Windows

#### Option 1: Using vcpkg (Recommended)

```bash
# Clone vcpkg
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg

# Bootstrap vcpkg
./bootstrap-vcpkg.bat

# Install SFML
./vcpkg install sfml:x64-windows

# Integrate with Visual Studio (if using)
./vcpkg integrate install
```

#### Option 2: Manual Installation

1. Download SFML from https://www.sfml-dev.org/download.php
   - Choose: "GCC 7.3.0 MinGW (DW2) - 64-bit" for MinGW
   - Or: "Visual C++ 15 (2017) - 64-bit" for Visual Studio

2. Extract to `C:\SFML\`

3. Add to PATH:
   - System Properties → Environment Variables
   - Add `C:\SFML\bin` to PATH

4. Copy DLLs to project:
   ```bash
   # From SFML/bin, copy these to your game's build folder:
   sfml-graphics-2.dll
   sfml-window-2.dll
   sfml-system-2.dll
   ```

### Linux (Ubuntu/Debian)

```bash
# Update package list
sudo apt-get update

# Install SFML development files
sudo apt-get install libsfml-dev

# Verify installation
pkg-config --modversion sfml-all
```

### Linux (Fedora)

```bash
# Install SFML
sudo dnf install SFML-devel

# Verify
pkg-config --modversion sfml-all
```

### macOS

```bash
# Install Homebrew (if not already installed)
/bin/bash -c "$(curl -fsSL https://raw.githubusercontent.com/Homebrew/install/HEAD/install.sh)"

# Install SFML
brew install sfml

# Verify
brew info sfml
```

### Verify SFML Installation

Create a test file `test.cpp`:

```cpp
#include <SFML/Graphics.hpp>
#include <iostream>

int main() {
    std::cout << "SFML installed successfully!" << std::endl;
    sf::RenderWindow window(sf::VideoMode(200, 200), "SFML Test");
    return 0;
}
```

Compile and run:

```bash
# Linux/Mac
g++ test.cpp -o test -lsfml-graphics -lsfml-window -lsfml-system
./test

# Windows (MinGW)
g++ test.cpp -o test.exe -lsfml-graphics -lsfml-window -lsfml-system
test.exe
```

If you see "SFML installed successfully!" and a window appears briefly, you're good to go!

## Building the Game

### Clone the Repository

```bash
# Navigate to your projects folder
cd ~/Projects  # or wherever you keep code

# Clone (if using git)
git clone <repository-url>
cd AdventureGame

# Or if you have the files locally, just navigate there
cd /path/to/AdventureGame
```

### Build with Make (Simplest)

```bash
# Build the game
make

# Output:
# Compiling src/main.cpp...
# Compiling src/Player.cpp...
# Linking...
# Build complete! Run with: ./build/AdventureGame

# Run the game
./build/AdventureGame

# Or build and run in one command
make run
```

### Build with CMake (Cross-Platform)

```bash
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build
cmake --build .

# On Linux/Mac
./AdventureGame

# On Windows
AdventureGame.exe

# Or use Release mode for better performance
cmake -DCMAKE_BUILD_TYPE=Release ..
cmake --build .
```

### Troubleshooting Build Issues

#### "SFML not found"

**CMake**:
```bash
# Specify SFML directory
cmake -DSFML_DIR="/path/to/SFML/lib/cmake/SFML" ..

# Example (Windows)
cmake -DSFML_DIR="C:/SFML/lib/cmake/SFML" ..
```

**Make**:
```bash
# Edit Makefile, add include/lib paths
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude -I/path/to/SFML/include
LDFLAGS = -L/path/to/SFML/lib -lsfml-graphics -lsfml-window -lsfml-system
```

#### "Missing DLLs" (Windows)

Copy SFML DLLs to your `build/` folder:
- `sfml-graphics-2.dll`
- `sfml-window-2.dll`
- `sfml-system-2.dll`

#### "Undefined reference to..."

You're missing a library flag. Add to LDFLAGS:
```bash
-lsfml-graphics -lsfml-window -lsfml-system
```

## Project Structure

```
AdventureGame/
├── src/                    # Source files (.cpp)
│   ├── main.cpp            # Entry point, game loop
│   └── Player.cpp          # Player implementation
│
├── include/                # Header files (.h)
│   └── Player.h            # Player class definition
│
├── assets/                 # Game assets (graphics, sounds)
│   ├── sprites/            # Character sprites (empty for now)
│   ├── tiles/              # Map tiles
│   ├── sounds/             # Sound effects
│   └── music/              # Background music
│
├── build/                  # Build output (gitignored)
│   └── AdventureGame       # Compiled executable
│
├── Documentation/          # Technical documentation
│   ├── Architecture.md     # System architecture
│   ├── GameLoop.md         # Game loop details
│   ├── PlayerSystem.md     # Player class details
│   ├── CodeConventions.md  # Code style guide
│   └── GettingStarted.md   # This file!
│
├── CMakeLists.txt          # CMake build config
├── Makefile                # Simple Makefile
├── README.md               # Project overview
└── .gitignore              # Git ignore rules
```

### Key Files to Know

| File | Purpose | Modify When |
|------|---------|-------------|
| [src/main.cpp](../src/main.cpp) | Game loop, window setup | Adding new game systems |
| [src/Player.cpp](../src/Player.cpp) | Player logic | Changing player behavior |
| [include/Player.h](../include/Player.h) | Player interface | Adding player methods |
| [Makefile](../Makefile) | Build script | Adding new source files |
| [CMakeLists.txt](../CMakeLists.txt) | CMake config | Adding new source files |

## Your First Change

Let's make a simple change to understand the workflow!

### Goal: Change Player Color

**Current**: Player is green
**New**: Player will be blue

### Step 1: Find the Code

Open [src/Player.cpp](../src/Player.cpp) and find the constructor:

```cpp
Player::Player(float startX, float startY)
    : m_moveSpeed(200.0f),
      m_velocity(0.0f, 0.0f)
{
    m_shape.setSize(sf::Vector2f(32.0f, 32.0f));
    m_shape.setFillColor(sf::Color::Green);  // ← This line!
    m_shape.setPosition(startX, startY);
}
```

### Step 2: Modify the Code

Change `Green` to `Blue`:

```cpp
m_shape.setFillColor(sf::Color::Blue);  // Changed!
```

### Step 3: Rebuild

```bash
make clean
make
```

### Step 4: Run

```bash
./build/AdventureGame
```

You should now see a **blue square** instead of green!

### Step 5: Experiment

Try other colors:
- `sf::Color::Red`
- `sf::Color::Yellow`
- `sf::Color::Magenta`
- `sf::Color(255, 128, 0)` - Custom color (R, G, B)

### Bonus: Change Player Size

Find this line:
```cpp
m_shape.setSize(sf::Vector2f(32.0f, 32.0f));
```

Change to:
```cpp
m_shape.setSize(sf::Vector2f(48.0f, 48.0f));  // Bigger!
```

Rebuild and run to see a bigger player!

## Development Workflow

### Typical Development Cycle

```
1. Read documentation (understand system)
   ↓
2. Make code changes
   ↓
3. Rebuild (make or cmake)
   ↓
4. Test in game
   ↓
5. Debug if needed
   ↓
6. Repeat until working
   ↓
7. Commit changes (git)
```

### Hot Reload Workflow

Since we don't have hot reload (code changes require rebuild):

```bash
# Terminal 1: Watch for changes and auto-rebuild
while true; do
    make
    sleep 2
done

# Terminal 2: Run game repeatedly for testing
while true; do
    ./build/AdventureGame
done
```

Or use a file watcher like `entr`:

```bash
# Install entr (one-time)
sudo apt install entr  # Linux
brew install entr      # Mac

# Auto-rebuild on file changes
ls src/*.cpp include/*.h | entr make
```

### Code-Test Cycle Tips

1. **Make small changes**: Test one thing at a time
2. **Use cout for debugging**: `std::cout << "Value: " << x << std::endl;`
3. **Comment out code**: Test what difference it makes
4. **Keep backup**: Copy working version before big changes

## Debugging

### Print Debugging (Simplest)

```cpp
// In Player.cpp
void Player::update(float deltaTime) {
    std::cout << "Position: (" << m_shape.getPosition().x
              << ", " << m_shape.getPosition().y << ")" << std::endl;

    m_shape.move(m_velocity.x * m_moveSpeed * deltaTime,
                 m_velocity.y * m_moveSpeed * deltaTime);
}
```

Run game and watch console for output.

### Debug Build

Build with debug symbols:

```bash
# CMake
cmake -DCMAKE_BUILD_TYPE=Debug ..
cmake --build .

# Make (edit Makefile, add -g flag)
CXXFLAGS = -std=c++17 -Wall -Wextra -g -Iinclude
```

### GDB (Linux/Mac)

```bash
# Build with debug symbols
make clean
make CXXFLAGS="-std=c++17 -Wall -Wextra -g -Iinclude"

# Run with gdb
gdb ./build/AdventureGame

# GDB commands:
(gdb) run                    # Start program
(gdb) break Player.cpp:50    # Set breakpoint
(gdb) continue               # Continue execution
(gdb) print m_velocity       # Print variable
(gdb) backtrace              # Show call stack
```

### Visual Studio Code Debugging

Create `.vscode/launch.json`:

```json
{
    "version": "0.2.0",
    "configurations": [
        {
            "name": "Debug Game",
            "type": "cppdbg",
            "request": "launch",
            "program": "${workspaceFolder}/build/AdventureGame",
            "args": [],
            "stopAtEntry": false,
            "cwd": "${workspaceFolder}",
            "environment": [],
            "externalConsole": false,
            "MIMode": "gdb",
            "preLaunchTask": "build"
        }
    ]
}
```

Now you can:
- Set breakpoints by clicking left of line numbers
- Press F5 to start debugging
- Hover over variables to see values
- Step through code with F10/F11

### Common Issues & Solutions

#### Game crashes immediately

**Check**:
- SFML DLLs in correct location (Windows)
- Console output for error messages
- Return value of `loadFromFile()` calls

#### Player doesn't move

**Check**:
- `handleInput()` is being called
- `update()` is being called with deltaTime
- Print velocity to verify input detected
- Print position to verify it's changing

#### Choppy movement

**Check**:
- Using delta time? (`velocity * deltaTime`)
- Frame rate limited? (`setFramerateLimit(60)`)
- VSync off? (VSync can add input lag)

#### Code compiles but behavior unchanged

**Check**:
- Did you rebuild? (`make clean && make`)
- Running correct executable? (not old version)
- Changes saved? (check file modification time)

## Next Steps

### Learning Path

**Phase 1: Understand Current Code** (1-2 days)
- [ ] Read [Architecture.md](Architecture.md)
- [ ] Read [GameLoop.md](GameLoop.md)
- [ ] Read [PlayerSystem.md](PlayerSystem.md)
- [ ] Experiment with changing player speed, size, color
- [ ] Add `std::cout` statements to understand flow

**Phase 2: Small Modifications** (2-3 days)
- [ ] Change background color
- [ ] Add sprint mechanic (hold Shift to move faster)
- [ ] Add player trail effect (draw previous positions)
- [ ] Prevent player from leaving screen bounds

**Phase 3: New Features** (1-2 weeks)
- [ ] Add collision detection with screen edges
- [ ] Create a simple tile map
- [ ] Add a second entity (NPC or obstacle)
- [ ] Implement camera following player

**Phase 4: Advanced Systems** (2-4 weeks)
- [ ] Sprite-based graphics (replace rectangles)
- [ ] Animation system
- [ ] NPC dialogue system
- [ ] Inventory system

### Suggested First Tasks

#### Beginner: Add Sprint Mechanic

**Goal**: Hold Shift to move 2x faster

**Hint**: Check for `sf::Keyboard::LShift` in `handleInput()`

```cpp
void Player::handleInput() {
    // ... existing code ...

    // Check if shift is held
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::LShift)) {
        // TODO: Increase speed
    }
}
```

#### Intermediate: Boundary Collision

**Goal**: Keep player on screen

**Hint**: In `update()`, check position and clamp to screen bounds

```cpp
void Player::update(float deltaTime) {
    // Move player
    m_shape.move(/*...*/);

    // Get current position
    auto pos = m_shape.getPosition();

    // Clamp to screen (800x600)
    if (pos.x < 0) pos.x = 0;
    if (pos.x > 800 - 32) pos.x = 800 - 32;
    if (pos.y < 0) pos.y = 0;
    if (pos.y > 600 - 32) pos.y = 600 - 32;

    // Apply clamped position
    m_shape.setPosition(pos);
}
```

#### Advanced: Add Player Trail

**Goal**: Draw fading copies of player at previous positions

**Hint**: Store recent positions and draw them with decreasing opacity

### Resources

**SFML Documentation**:
- Official Tutorials: https://www.sfml-dev.org/tutorials/2.5/
- API Reference: https://www.sfml-dev.org/documentation/2.5.1/

**C++ Learning**:
- LearnCpp.com: https://www.learncpp.com/
- CppReference: https://en.cppreference.com/

**Game Development**:
- Game Programming Patterns: https://gameprogrammingpatterns.com/
- Lazy Foo's SDL tutorials (similar to SFML): https://lazyfoo.net/tutorials/SDL/

**This Project's Docs**:
- [Architecture.md](Architecture.md) - System design
- [GameLoop.md](GameLoop.md) - Game loop details
- [PlayerSystem.md](PlayerSystem.md) - Player implementation
- [CodeConventions.md](CodeConventions.md) - Style guide

### Getting Help

**Before asking**:
1. Read error message carefully
2. Check relevant documentation file
3. Try adding debug prints
4. Search online for error message

**When asking**:
- Include error message (full output)
- Show what you tried
- Explain expected vs actual behavior
- Provide minimal code example

**Where to ask**:
- Project issues/discussions
- SFML forums: https://en.sfml-dev.org/forums/
- Stack Overflow (tag: sfml, c++)
- r/gamedev, r/cpp_questions on Reddit

## Development Tips

### VSCode Setup

**Recommended Extensions**:
- C/C++ (Microsoft)
- CMake Tools
- GitLens
- Code Spell Checker

**Settings** (`.vscode/settings.json`):
```json
{
    "editor.tabSize": 4,
    "editor.insertSpaces": true,
    "editor.rulers": [100],
    "files.associations": {
        "*.h": "cpp"
    },
    "C_Cpp.default.cppStandard": "c++17"
}
```

### Git Workflow

```bash
# Check status
git status

# See changes
git diff

# Stage files
git add src/Player.cpp

# Commit
git commit -m "feat: Add sprint mechanic with Shift key"

# View log
git log --oneline

# Create branch for feature
git checkout -b feature/sprint-mechanic
```

### Productivity Tips

1. **Use two monitors**: Code on one, game on other
2. **Learn keyboard shortcuts**: Speed up navigation
3. **Keep notes**: Document what you learn
4. **Take breaks**: Fresh eyes catch bugs faster
5. **Read existing code**: Learn from what's already there

## Conclusion

You're now ready to start developing! Remember:

- Start small (change colors, sizes)
- Read the documentation
- Experiment and break things (that's how you learn!)
- Ask questions when stuck
- Have fun building your game!

**Next Steps**:
1. Build the game successfully
2. Make your first change (change player color)
3. Read [Architecture.md](Architecture.md) to understand the system
4. Pick a task from the suggestions above

Welcome to the project, and happy coding!

**Last Updated**: 2025-10-24
