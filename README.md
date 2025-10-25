# Adventure Game

A 2D top-down adventure game inspired by Undertale and Stardew Valley, built with C++ and SFML.

## Features (Current - v0.2.2)

- ✅ Game window with 60 FPS
- ✅ Controllable player character (green square)
- ✅ Smooth 4-directional movement (WASD/Arrow keys)
- ✅ Delta time for frame-rate independent movement
- ✅ Collision detection system (AABB)
- ✅ Boundary enforcement (player stays on screen)
- ✅ Tile-based world map system (grid-based levels)
- ✅ Multiple tile types (grass, dirt, water, walls, stone)
- ✅ Tile-based collision (walls, water are solid)
- ✅ Wall-sliding collision (smooth diagonal movement)
- ✅ **Camera system with smooth following** (deadzone + lerp)
- ✅ **Viewport scrolling** (camera follows player through world)
- ✅ **World bounds enforcement** (camera never shows outside map)
- ✅ Clean, modular code structure
- ✅ Comprehensive documentation (~7,000 lines)

## Project Structure

```
AdventureGame/
├── src/              # Source code (.cpp files)
│   ├── main.cpp      # Main game loop and window
│   └── Player.cpp    # Player implementation
├── include/          # Header files (.h files)
│   └── Player.h      # Player class definition
├── assets/           # Game assets (sprites, sounds, etc.)
│   ├── sprites/      # Character and object sprites
│   ├── tiles/        # Tile graphics for maps
│   ├── sounds/       # Sound effects
│   └── music/        # Background music
├── Documentation/    # Technical documentation
│   ├── README.md           # Documentation index
│   ├── Architecture.md     # System architecture & design patterns
│   ├── GameLoop.md         # Game loop deep dive
│   ├── PlayerSystem.md     # Player class implementation details
│   ├── CodeConventions.md  # Coding standards & style guide
│   └── GettingStarted.md   # Developer onboarding guide
├── build/            # Build output (generated)
├── CMakeLists.txt    # CMake build configuration
├── Makefile          # Simple Makefile build
└── README.md         # This file!
```

## Prerequisites

You need to install SFML (Simple and Fast Multimedia Library) before building the game.

### Windows

**Option 1: Using vcpkg (Recommended)**
```bash
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.bat
./vcpkg install sfml:x64-windows
```

**Option 2: Manual Installation**
1. Download SFML from https://www.sfml-dev.org/download.php
2. Extract to `C:\SFML`
3. Add `C:\SFML\bin` to your PATH

### Linux (Ubuntu/Debian)

```bash
sudo apt-get update
sudo apt-get install libsfml-dev
```

### Linux (Fedora)

```bash
sudo dnf install SFML-devel
```

### macOS

```bash
brew install sfml
```

## Building the Game

### Option 1: Using Make (Simple)

```bash
# Build the game
make

# Build and run
make run

# Clean build files
make clean
```

### Option 2: Using CMake (Recommended for cross-platform)

```bash
# Create build directory
mkdir -p build
cd build

# Generate build files
cmake ..

# Build the game
cmake --build .

# Run the game
./AdventureGame          # Linux/Mac
# or
AdventureGame.exe        # Windows
```

## Controls

| Key | Action |
|-----|--------|
| **W** or **↑** | Move Up |
| **S** or **↓** | Move Down |
| **A** or **←** | Move Left |
| **D** or **→** | Move Right |
| **ESC** | Quit Game |

## Development Roadmap

### Phase 1: Core Mechanics ✅
- [x] Basic window and game loop
- [x] Player movement
- [ ] Collision detection
- [ ] Tile-based map system

### Phase 2: World Building
- [ ] Map loading from files
- [ ] Multiple areas/rooms
- [ ] Decorative tiles and objects
- [ ] Camera system (follows player)

### Phase 3: Interaction
- [ ] NPC system
- [ ] Dialogue system
- [ ] Item pickups
- [ ] Inventory system

### Phase 4: Story & Quests
- [ ] Quest system
- [ ] Story progression tracking
- [ ] Save/Load game

### Phase 5: Polish
- [ ] Pixel art sprites
- [ ] Sound effects
- [ ] Background music
- [ ] Animations

## Architecture Overview

### Game Loop
The game follows a standard game loop pattern:
1. **Event Handling** - Process window events (close, keyboard, etc.)
2. **Update** - Update game state (movement, collisions, AI)
3. **Render** - Draw everything to the screen

### Delta Time
We use delta time to ensure smooth, consistent movement regardless of frame rate:
```cpp
movement = speed * deltaTime
```
This means the player moves the same distance per second on all computers!

### Class Structure
- **Player** - Handles player state, movement, and rendering
- (More classes coming soon: Map, NPC, Item, etc.)

## Code Style Guide

- **Comments**: Explain WHY, not WHAT (code shows what)
- **Naming**:
  - Classes: `PascalCase` (e.g., `Player`, `TileMap`)
  - Functions: `camelCase` (e.g., `handleInput`, `updatePosition`)
  - Member variables: `m_camelCase` (e.g., `m_moveSpeed`, `m_position`)
- **Formatting**: Use 4 spaces for indentation

## Troubleshooting

### "SFML not found" error
- Make sure SFML is properly installed
- On Windows, ensure SFML DLLs are in the same folder as the executable
- Try using CMake with: `cmake -DSFML_DIR="path/to/sfml/lib/cmake/SFML" ..`

### Game window doesn't appear
- Check console output for errors
- Make sure your graphics drivers are up to date

### Player moves too fast/slow
- This might happen on very fast/slow computers
- Check that delta time is being calculated correctly in main.cpp

## Documentation

Comprehensive technical documentation is available in the [Documentation/](Documentation/) folder:

- **[Getting Started](Documentation/GettingStarted.md)** - Setup guide for new developers
- **[Architecture](Documentation/Architecture.md)** - System design and patterns
- **[Game Loop](Documentation/GameLoop.md)** - Game loop implementation details
- **[Player System](Documentation/PlayerSystem.md)** - Player class deep dive
- **[Code Conventions](Documentation/CodeConventions.md)** - Coding standards and style guide

**Total Documentation**: ~3,700 lines covering code, logic, and architecture

Start with the [Documentation Index](Documentation/README.md) for guided navigation.

## Contributing

This is a personal learning project, but feel free to:
- Report bugs
- Suggest features
- Share your own modifications!

## License

This project is for educational purposes. Feel free to use and modify!

## Acknowledgments

- **SFML** - Amazing multimedia library
- **Undertale** (Toby Fox) - Inspiration
- **Stardew Valley** (ConcernedApe) - Inspiration

---

**Current Version**: 0.2.1 (Tile-Based World Map)

**Last Updated**: 2025-10-25
