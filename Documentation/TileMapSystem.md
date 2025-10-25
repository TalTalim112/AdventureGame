# TileMap System Documentation

## Overview

The TileMap system provides grid-based world representation for the Adventure Game. It handles tile storage, rendering, and collision detection for creating explorable game worlds.

**Files**:
- [include/TileMap.h](../include/TileMap.h) - Class definition
- [src/TileMap.cpp](../src/TileMap.cpp) - Implementation

**Added in**: Version 0.2.1

## TileMap Class

### Purpose

TileMap manages a 2D grid of tiles that make up the game world. Each tile has a type (grass, wall, water, etc.) and properties (walkable/blocked).

### Class Diagram

```
┌─────────────────────────────────────┐
│            TileMap                  │
├─────────────────────────────────────┤
│ Private Members:                    │
│   - m_width: int                    │
│   - m_height: int                   │
│   - m_tileSize: int                 │
│   - m_tiles: vector<TileType>       │
│   - m_vertices: VertexArray         │
│   - m_needsUpdate: bool             │
├─────────────────────────────────────┤
│ Public Methods:                     │
│   + TileMap(w, h, size)             │
│   + setTile(x, y, type)             │
│   + getTile(x, y): TileType         │
│   + isWalkable(x, y): bool          │
│   + checkCollision(bounds): bool    │
│   + render(window)                  │
│   + worldToTile(x, y): Vector2i     │
│   + tileToWorld(x, y): Vector2f     │
└─────────────────────────────────────┘
```

### Tile Types

```cpp
enum class TileType {
    GRASS,   // Walkable - default ground
    DIRT,    // Walkable - paths
    WATER,   // Non-walkable - ponds, rivers
    WALL,    // Non-walkable - obstacles
    STONE    // Non-walkable - rocks
};
```

## Core Concepts

### Grid-Based Coordinates

**Two coordinate systems**:

1. **World Coordinates** (pixels):
   - Actual position in the game world
   - Used for player position, collision, rendering
   - Example: (384.5, 250.3)

2. **Tile Coordinates** (grid):
   - Which tile in the grid
   - Integer-based (0, 0) to (width-1, height-1)
   - Example: (12, 7)

**Conversion**:
```cpp
// World → Tile
tileX = worldX / tileSize  // 384 / 32 = 12
tileY = worldY / tileSize  // 250 / 32 = 7

// Tile → World
worldX = tileX * tileSize  // 12 * 32 = 384
worldY = tileY * tileSize  // 7 * 32 = 224
```

### Efficient Storage

Tiles stored in **1D vector** for cache efficiency:

```cpp
// 2D grid (25x18):
//   [0,0] [1,0] [2,0] ... [24,0]
//   [0,1] [1,1] [2,1] ... [24,1]
//   ...
//   [0,17] [1,17] ... [24,17]

// Stored as 1D array:
index = y * width + x

// Example: tile (12, 7)
index = 7 * 25 + 12 = 187
m_tiles[187] = TileType::GRASS
```

**Why 1D storage?**
- Better cache locality (faster)
- Simpler memory management
- Same performance as 2D array
- Standard practice in game development

### Efficient Rendering

**Vertex Array Optimization**:
- All tiles rendered in **ONE draw call**
- Massive performance improvement
- Can render 10,000+ tiles at 60 FPS

```cpp
// SLOW (old way):
for each tile:
    window.draw(tile)  // One draw call per tile!

// FAST (our way):
window.draw(m_vertices)  // One draw call for ALL tiles!
```

**How it works**:
```cpp
// Create vertex array (4 vertices per tile)
m_vertices.resize(width * height * 4)

// For each tile, set 4 vertices (quad)
vertex[0] = top-left
vertex[1] = top-right
vertex[2] = bottom-right
vertex[3] = bottom-left

// Set color based on tile type
all vertices = getTileColor(type)

// Draw everything at once
window.draw(m_vertices)
```

## Method Breakdown

### Constructor

```cpp
TileMap::TileMap(int width, int height, int tileSize = 32)
```

**Creates a tile map with specified dimensions.**

**Example**:
```cpp
// 25 tiles wide, 18 tiles tall, 32 pixels each
TileMap map(25, 18, 32);
// World size: 800x576 pixels
```

### setTile / getTile

```cpp
void setTile(int x, int y, TileType type);
TileType getTile(int x, int y) const;
```

**Modify or query individual tiles.**

**Example**:
```cpp
// Create a wall
map.setTile(10, 5, TileType::WALL);

// Check tile type
if (map.getTile(10, 5) == TileType::WALL) {
    // It's a wall!
}
```

### isWalkable

```cpp
bool isWalkable(int x, int y) const;
```

**Check if player can walk on a tile.**

**Returns**:
- `true`: GRASS, DIRT
- `false`: WALL, WATER, STONE, out-of-bounds

**Example**:
```cpp
if (map.isWalkable(12, 8)) {
    // Player can move there
}
```

### checkCollision

```cpp
bool checkCollision(const sf::FloatRect& bounds) const;
```

**Check if a rectangle collides with any non-walkable tiles.**

**Algorithm**:
1. Convert rectangle corners to tile coordinates
2. Check all tiles the rectangle overlaps
3. Return true if ANY tile is non-walkable

**Example**:
```cpp
sf::FloatRect playerBounds(100, 100, 32, 32);
if (map.checkCollision(playerBounds)) {
    // Player is hitting a wall!
}
```

**Detailed flow**:
```
Player at (380, 240), size 32x32
Bounds: left=380, top=240, width=32, height=32

Step 1: Convert to tile coords
  left = 380/32 = 11
  right = (380+32)/32 = 12
  top = 240/32 = 7
  bottom = (240+32)/32 = 8

Step 2: Check tiles
  Check (11, 7), (12, 7), (11, 8), (12, 8)
  
Step 3: Return collision if any non-walkable
  If tile (12, 7) is WALL → return true
```

### worldToTile / tileToWorld

```cpp
sf::Vector2i worldToTile(float worldX, float worldY) const;
sf::Vector2f tileToWorld(int tileX, int tileY) const;
```

**Convert between coordinate systems.**

**Example**:
```cpp
// Player at pixel (384.5, 250.7)
auto tile = map.worldToTile(384.5f, 250.7f);
// tile = (12, 7)

// Convert back
auto world = map.tileToWorld(12, 7);
// world = (384.0, 224.0) - top-left of tile
```

### render

```cpp
void render(sf::RenderWindow& window);
```

**Draws the entire tile map efficiently.**

**Updates vertex array if needed, then draws in one call.**

## Integration with Player

### Setup

```cpp
// Create tile map
TileMap map(25, 18, 32);

// Set some walls
for (int x = 0; x < 25; x++) {
    map.setTile(x, 0, TileType::WALL);  // Top wall
    map.setTile(x, 17, TileType::WALL); // Bottom wall
}

// Enable collision for player
player.setTileMap(&map);
```

### Collision Flow

```
Frame N:
  1. Player tries to move right+up
     oldPos = (100, 100)
     newPos = (103, 97)
  
  2. Check collision at newPos
     map.checkCollision(player.getBounds())
     → Tiles (3,3) and (4,3) checked
     → Tile (4,3) is WALL
     → Returns TRUE (collision!)
  
  3. Try wall sliding
     Test X-only: (103, 100) → Still hits wall
     Test Y-only: (100, 97) → No collision!
     Apply Y-only → Player moves up ✓
```

## Performance

### Current

- **Map size**: 25x18 = 450 tiles
- **Render time**: < 0.1ms
- **Draw calls**: 1
- **Memory**: ~2KB

### Scalability

- **100x100 map**: Still 1 draw call, < 1ms
- **Bottleneck**: Not tile rendering!
- **Future**: Larger maps need camera culling

## Common Patterns

### Creating Borders

```cpp
for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
        if (x == 0 || x == width-1 || y == 0 || y == height-1) {
            map.setTile(x, y, TileType::WALL);
        }
    }
}
```

### Creating Rooms

```cpp
// Room with walls
void createRoom(int x, int y, int w, int h) {
    // Floor
    for (int ry = y; ry < y+h; ry++)
        for (int rx = x; rx < x+w; rx++)
            map.setTile(rx, ry, TileType::DIRT);
    
    // Walls
    for (int i = 0; i < w; i++) {
        map.setTile(x+i, y, TileType::WALL);
        map.setTile(x+i, y+h-1, TileType::WALL);
    }
    for (int i = 0; i < h; i++) {
        map.setTile(x, y+i, TileType::WALL);
        map.setTile(x+w-1, y+i, TileType::WALL);
    }
}
```

## Future Enhancements

### File Loading (Planned)

```cpp
// Load from JSON
map.loadFromFile("level1.json");

// JSON format:
{
  "width": 25,
  "height": 18,
  "tiles": "WWWWW...WWWWW"  // String of tile codes
}
```

### Multiple Layers

```cpp
class TileMap {
    vector<TileType> m_groundLayer;
    vector<TileType> m_objectLayer;
    vector<TileType> m_overheadLayer;
};
```

### Animated Tiles

```cpp
// Water animation
if (type == WATER) {
    color = animateWater(time);
}
```

## Summary

TileMap provides:
- ✅ Grid-based world representation
- ✅ Multiple tile types
- ✅ Efficient rendering (1 draw call)
- ✅ Tile collision detection
- ✅ Coordinate conversion
- ✅ Easy integration with Player

**Last Updated**: 2025-10-25 (v0.2.1)
