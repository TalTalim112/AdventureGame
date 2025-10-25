# Architecture Documentation

## Overview

This document describes the overall architecture and design patterns used in the Adventure Game project. The game follows a component-based architecture with clear separation of concerns.

## High-Level Architecture

```
┌─────────────────────────────────────────────────────────┐
│                     Main Game Loop                       │
│                      (main.cpp)                          │
└─────────────────┬───────────────────────┬───────────────┘
                  │                       │
         ┌────────▼────────┐     ┌───────▼────────┐
         │  Event Handler  │     │  Delta Time    │
         │                 │     │  Calculator    │
         └────────┬────────┘     └───────┬────────┘
                  │                      │
         ┌────────▼──────────────────────▼────────┐
         │          Update Phase                   │
         │  - Player Input                         │
         │  - Physics/Movement                     │
         │  - Collision Detection                  │
         │  - Game State Updates (future)          │
         └────────┬────────────────────────────────┘
                  │
         ┌────────▼────────────────────────────────┐
         │          Render Phase                   │
         │  - Clear Screen                         │
         │  - Draw Map (future)                    │
         │  - Draw Entities (Player, NPCs, etc.)   │
         │  - Draw UI (future)                     │
         │  - Display Frame                        │
         └─────────────────────────────────────────┘
```

## Design Patterns

### 1. **Game Loop Pattern**

The core of the game follows the standard game loop pattern:

```cpp
while (window.isOpen())
{
    // 1. Event Handling
    handleEvents();

    // 2. Update
    update(deltaTime);

    // 3. Render
    render();
}
```

**Why this pattern?**
- Clear separation of input, logic, and rendering
- Consistent frame timing
- Easy to understand and extend

**Location**: [src/main.cpp:40-78](../src/main.cpp#L40-L78)

### 2. **Entity Component System (Future)**

Currently, we have a simple object-oriented approach with the `Player` class. As the game grows, we'll transition to a component-based architecture:

```
Entity (GameObject)
├── Component: Transform (position, rotation, scale)
├── Component: Sprite (visual representation)
├── Component: Controller (handles input)
├── Component: Collider (physics/collision)
└── Component: Stats (health, speed, etc.)
```

**Current State**: Simple OOP with Player class
**Future State**: Full ECS for NPCs, items, enemies, etc.

### 3. **Delta Time for Frame Independence**

All movement and time-based calculations use delta time:

```cpp
movement = speed * deltaTime
```

**Why?**
- Ensures consistent gameplay on different hardware
- 60 FPS machine and 144 FPS machine have same game speed
- Professional game development standard

**Implementation**: [src/main.cpp:43](../src/main.cpp#L43)

### 4. **Encapsulation & Single Responsibility**

Each class has a single, well-defined purpose:

| Class | Responsibility |
|-------|---------------|
| `Player` | Player state, movement, rendering, collision (boundary & tile) |
| `Collision` | Collision detection algorithms (AABB, boundary clamping) |
| `TileMap` | Grid-based world, tile rendering, tile collision detection |
| `Camera` | View management, following player, world bounds enforcement |
| `main()` | Window management, game loop orchestration |
| (Future) `NPC` | NPC behavior and dialogue |
| (Future) `GameState` | Save data, progression tracking |

## Directory Structure Philosophy

```
AdventureGame/
├── src/              # Implementation files (.cpp)
│   └── *.cpp         # One implementation per class
├── include/          # Header files (.h)
│   └── *.h           # Public interfaces and class definitions
├── assets/           # Game content (NOT code)
│   ├── sprites/      # Visual assets
│   ├── tiles/        # Map tiles
│   ├── sounds/       # Audio effects
│   └── music/        # Background music
├── build/            # Build artifacts (git ignored)
├── Documentation/    # Technical documentation
└── tests/            # Unit tests (future)
```

**Rationale**:
- Clear separation of code (.cpp/.h) and data (assets)
- Header files define "what", source files define "how"
- Build artifacts isolated from source code
- Easy to navigate for new developers

## Core Systems

### 1. Window & Rendering System

**Responsibility**: Managing the game window and rendering pipeline

**Key Components**:
- `sf::RenderWindow` - SFML window object
- Frame rate limiting (60 FPS)
- VSync disabled (using manual frame limiting for consistency)

**Code Location**: [src/main.cpp:19-22](../src/main.cpp#L19-L22)

**Rendering Order**:
1. Clear screen (background color)
2. Draw map layers (future)
3. Draw entities (player, NPCs, items)
4. Draw UI elements (future)
5. Display frame buffer

### 2. Input System

**Current Implementation**: Polling-based input

```cpp
// Real-time input (held keys)
if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    // Continuous movement
}

// Event-based input (single press)
if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Escape) {
        // Menu toggle
    }
}
```

**When to use each**:
- **Polling** (`isKeyPressed`): Movement, continuous actions
- **Events** (`Event::KeyPressed`): Menus, dialogue advancement, inventory

**Code Location**:
- Polling: [src/Player.cpp:32-54](../src/Player.cpp#L32-L54)
- Events: [src/main.cpp:48-60](../src/main.cpp#L48-L60)

### 3. Collision System

**Responsibility**: Detecting and responding to collisions between game objects

**Key Components**:
- `Collision` utility class (static methods)
- AABB (Axis-Aligned Bounding Box) collision detection
- Boundary clamping for screen/world limits
- Foundation for tile and entity collision

**Code Location**: [include/Collision.h](../include/Collision.h), [src/Collision.cpp](../src/Collision.cpp)

**Current Features**:
- Screen boundary enforcement (player can't leave window)
- Rectangle-rectangle collision detection
- Point-in-rectangle testing
- Collision overlap calculation

**Collision Detection Algorithm (AABB)**:
```cpp
// Two rectangles collide if they overlap on BOTH X and Y axes
bool xOverlap = (rect1.left < rect2.left + rect2.width) &&
                (rect1.left + rect1.width > rect2.left);
bool yOverlap = (rect1.top < rect2.top + rect2.height) &&
                (rect1.top + rect1.height > rect2.top);
return xOverlap && yOverlap;
```

**Boundary Clamping**:
```cpp
// Keep entity within bounds
clampedPos.x = std::max(rect.left, bounds.left);
clampedPos.x = std::min(clampedPos.x, bounds.left + bounds.width - rect.width);
// Similar for Y axis
```

**Integration with Player** [src/Player.cpp:79-92](../src/Player.cpp#L79-L92):
- Player moves normally
- After movement, check if within bounds
- If outside, clamp position back to valid area
- Results in smooth "hard stop" at boundaries

**Future Enhancements**:
- Entity-vs-entity collision (NPCs, enemies)
- Trigger zones (area enter/exit events)
- Collision layers/masks

### 4. TileMap System

**Responsibility**: Grid-based world representation and tile collision

**Key Components**:
- `TileMap` class for world data
- Grid-based tile storage (2D array)
- Multiple tile types (grass, dirt, water, wall, stone)
- Efficient rendering via vertex arrays
- Tile-based collision detection

**Code Location**: [include/TileMap.h](../include/TileMap.h), [src/TileMap.cpp](../src/TileMap.cpp)

**Tile Types**:
```cpp
enum class TileType {
    GRASS,   // Walkable
    DIRT,    // Walkable
    WATER,   // Non-walkable
    WALL,    // Non-walkable
    STONE    // Non-walkable
};
```

**Grid Structure**:
- World divided into uniform grid (e.g., 25x18 tiles)
- Each tile is 32x32 pixels
- Tiles stored in 1D vector: `index = y * width + x`

**Rendering Optimization**:
```cpp
// All tiles rendered in ONE draw call (very efficient!)
sf::VertexArray m_vertices;  // 4 vertices per tile
window.draw(m_vertices);      // Single draw call for entire map
```

**Tile Collision Algorithm** [src/TileMap.cpp:90-106](../src/TileMap.cpp#L90-L106):
```cpp
// Get tiles that rectangle overlaps
int left = bounds.left / tileSize;
int right = (bounds.left + bounds.width) / tileSize;
int top = bounds.top / tileSize;
int bottom = (bounds.top + bounds.height) / tileSize;

// Check all overlapped tiles
for (y = top to bottom)
    for (x = left to right)
        if (!isWalkable(x, y))
            return COLLISION
```

**Wall Sliding Collision** [src/Player.cpp:84-116](../src/Player.cpp#L84-L116):
- Player tries to move diagonally
- If blocked, try X-only movement
- If X blocked, try Y-only movement
- Allows smooth sliding along walls
- Example: Right+Up into right wall = slides up

**Integration with Player**:
- Player holds pointer to TileMap
- Checks collision every frame after movement
- Implements wall sliding for smooth navigation

**Future Enhancements**:
- Load maps from files (JSON/TMX format)
- Multiple map layers (ground, objects, overhead)
- Animated tiles (water, lava)
- Tile properties (slippery ice, conveyor belts)

### 5. Camera System

**Responsibility**: Managing viewport and following player through the world

**Key Components**:
- `Camera` class for view management
- Deadzone system for smooth following
- World bounds clamping to prevent showing outside map
- Smooth lerp (interpolation) for natural camera movement
- View transformation for rendering

**Code Location**: [include/Camera.h](../include/Camera.h), [src/Camera.cpp](../src/Camera.cpp)

**Camera Features**:

1. **Deadzone System**:
   - Player can move within a rectangle (deadzone) without moving camera
   - Only when player exits deadzone does camera start following
   - Default: 120x90 pixel deadzone (configurable)
   - Reduces camera "jitter" during small movements

2. **Smooth Lerping**:
   ```cpp
   // Smooth interpolation toward target
   position += (target - position) * lerpSpeed * deltaTime
   ```
   - Creates natural, professional camera feel
   - Default lerp speed: 0.15 (configurable)
   - Prevents jarring instant camera snaps

3. **World Bounds Clamping**:
   - Camera cannot show areas outside the world
   - Ensures viewport stays within map boundaries
   - Handles edge cases (world smaller than viewport)

   ```cpp
   // Clamp camera so viewport stays in world
   minX = worldBounds.left + viewportWidth/2
   maxX = worldBounds.right - viewportWidth/2
   camera.x = clamp(camera.x, minX, maxX)
   ```

4. **Coordinate Conversion**:
   - World coordinates: actual game positions (e.g., player at 500, 300)
   - Screen coordinates: pixels on screen (e.g., player drawn at 400, 300)
   - Camera handles conversion automatically

**Camera Update Flow** [src/Camera.cpp:14-27](../src/Camera.cpp#L14-L27):
```
1. Apply deadzone logic to target position
   → Determine if camera should move

2. Smooth lerp toward desired position
   → position += (desired - position) * lerpSpeed

3. Clamp to world bounds
   → Ensure viewport stays within map

4. Update SFML view
   → Set view center to camera position
```

**Integration with Rendering** [src/main.cpp:118-119](../src/main.cpp#L118-L119):
```cpp
// Set camera view before rendering
window.setView(camera.getView());

// All subsequent draws use camera coordinates
tileMap.render(window);
player.render(window);
```

**Usage Example**:
```cpp
// Create camera matching window size
Camera camera(800.0f, 600.0f);

// Configure behavior
camera.setWorldBounds(tileMap.getBounds());
camera.setDeadzone(120.0f, 90.0f);
camera.setLerpSpeed(0.15f);

// Initialize position
camera.setPosition(player.getCenter());

// Game loop
while (running) {
    // Update camera to follow player
    camera.update(player.getCenter(), deltaTime);

    // Apply camera view
    window.setView(camera.getView());

    // Render (now in camera space)
    render();
}
```

**Why Deadzone + Lerp?**:
- **Without deadzone**: Camera moves for every tiny player movement (feels shaky)
- **Without lerp**: Camera snaps instantly to target (feels robotic)
- **With both**: Professional, smooth camera feel like AAA games

**Future Enhancements**:
- Camera shake effects (hits, explosions)
- Smooth zoom in/out
- Look-ahead offset (camera ahead of movement direction)
- Camera triggers/rails for cinematic moments
- Multiple camera modes (follow, fixed, rail-based)

### 6. Movement System

**Physics Model**: Velocity-based movement with normalization

```cpp
// Calculate desired direction
velocity = (input.x, input.y)  // [-1, 1] range

// Normalize (prevent faster diagonal movement)
if (length(velocity) != 0) {
    velocity = velocity / length(velocity)
}

// Apply speed and time
position += velocity * speed * deltaTime
```

**Implementation**: [src/Player.cpp:24-65](../src/Player.cpp#L24-L65)

**Future Enhancements**:
- Acceleration/deceleration (smooth start/stop)
- Friction/drag
- Collision response
- Tile-based movement snapping (optional, for retro feel)

## Data Flow

### Player Movement Data Flow

```
Keyboard Input
    ↓
Player::handleInput() ──→ Calculate velocity vector
    ↓
Player::update(dt) ──→ Apply velocity * speed * deltaTime
    ↓
sf::RectangleShape::move() ──→ Update position
    ↓
Player::render() ──→ Draw at new position
    ↓
Screen Display
```

### Main Loop Data Flow

```
┌─────────────────────────┐
│   sf::Clock::restart()  │ ──→ deltaTime
└────────────┬────────────┘
             │
┌────────────▼────────────┐
│  sf::Event::pollEvent() │ ──→ events (close, key press)
└────────────┬────────────┘
             │
┌────────────▼────────────┐
│  Player::handleInput()  │ ──→ velocity vector
└────────────┬────────────┘
             │
┌────────────▼────────────┐
│  Player::update(dt)     │ ──→ new position
└────────────┬────────────┘
             │
┌────────────▼────────────┐
│  Player::render()       │ ──→ draw calls
└────────────┬────────────┘
             │
┌────────────▼────────────┐
│  window.display()       │ ──→ screen output
└─────────────────────────┘
```

## Memory Management

### Current Strategy: Stack Allocation

```cpp
// Objects created on the stack (automatic memory management)
Player player(400.0f, 300.0f);
sf::Clock clock;
```

**Pros**:
- Simple, no manual memory management
- No memory leaks
- Fast allocation/deallocation

**Future Considerations**:
- When we have many entities (NPCs, items), we'll use:
  - `std::vector<std::unique_ptr<Entity>>` for dynamic entities
  - Object pools for frequently created/destroyed objects
  - Smart pointers (`unique_ptr`, `shared_ptr`) to avoid raw pointers

### SFML Resource Management

SFML objects (Textures, Fonts, Sounds) should be:
1. Loaded once at startup
2. Stored in a central resource manager
3. Accessed by reference/pointer (not copied)

**Why?** Copying textures is expensive!

```cpp
// GOOD - load once, use many times
sf::Texture playerTexture;
playerTexture.loadFromFile("player.png");
sprite1.setTexture(playerTexture);  // References same texture
sprite2.setTexture(playerTexture);

// BAD - expensive copy
sf::Texture texture1;
texture1.loadFromFile("player.png");
sf::Texture texture2 = texture1;  // EXPENSIVE COPY!
```

## Future Architecture Plans

### Phase 1: Tile System (Next)
- `TileMap` class for world representation
- Tile-based collision detection
- Map loading from files (JSON/TMX format)

### Phase 2: Entity System
- Base `Entity` class
- `NPC`, `Item`, `Obstacle` derived classes
- Entity manager for update/render all entities

### Phase 3: State Machine
- `GameState` interface
- States: `MenuState`, `PlayState`, `PauseState`, `DialogueState`
- State stack for overlay states (pause over game)

### Phase 4: Resource Manager
- `ResourceManager<T>` template class
- Centralized asset loading
- Resource caching to prevent duplicates

### Phase 5: Save System
- Serialization of game state
- Save/load functionality
- Player progression tracking

## Performance Considerations

### Current Performance Profile

- **Target**: 60 FPS (16.67ms per frame)
- **Current bottleneck**: None (simple rendering)
- **Future bottlenecks**:
  - Tile rendering (hundreds of tiles per frame)
  - Entity updates (many NPCs)
  - Pathfinding for AI

### Optimization Strategies (Future)

1. **Spatial Partitioning**: Only update/render visible entities
2. **Dirty Rectangles**: Only redraw changed areas
3. **Culling**: Skip rendering off-screen objects
4. **Level of Detail**: Simpler updates for distant objects
5. **Object Pooling**: Reuse memory for particles, projectiles

### Benchmarking Plan

```cpp
// Add timing for each phase
auto updateStart = clock.now();
update(deltaTime);
auto updateEnd = clock.now();
updateTime = updateEnd - updateStart;
```

Track:
- Update time (ms)
- Render time (ms)
- Entity count
- FPS stability

## Scalability

### Current Limitations
- Single-threaded (fine for 2D indie game)
- No networking (single-player only)
- Limited by SFML rendering speed (~10k sprites at 60fps)

### Designed for Growth
- Modular class structure (easy to add features)
- Clear interfaces (easy to swap implementations)
- Data-driven design (maps, dialogue in files, not code)

## Dependencies

### External Libraries

| Library | Purpose | Version |
|---------|---------|---------|
| SFML | Graphics, window, input | 2.5+ |
| (Future) nlohmann/json | Data file parsing | TBD |
| (Future) Catch2 | Unit testing | TBD |

### Why SFML?

**Pros**:
- Simple, beginner-friendly API
- Cross-platform (Windows, Linux, macOS)
- Active community
- Good documentation
- Lightweight

**Alternatives considered**:
- SDL2: More low-level, more complex
- Raylib: Simpler but less features
- Unity/Godot: Overkill for learning project

## Testing Strategy (Future)

### Unit Tests
- Test individual classes in isolation
- Mock SFML dependencies
- Test game logic separately from rendering

### Integration Tests
- Test system interactions
- Map loading → collision detection
- Dialogue system → game state

### Manual Testing Checklist
- Movement in all directions
- Collision with all tile types
- NPC dialogue flow
- Save/load functionality

## Documentation Maintenance

This document should be updated when:
- Adding new major systems
- Changing core architecture decisions
- Introducing new design patterns
- Refactoring major components

**Last Updated**: 2025-10-25 (Added Camera System - v0.2.2)
**Next Review**: After implementing NPC or inventory system
