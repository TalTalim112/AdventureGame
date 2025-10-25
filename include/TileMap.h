/*
 * TileMap.h - Tile-Based World Map
 *
 * This class represents the game world as a grid of tiles.
 * It handles:
 * - Tile data storage (grid-based)
 * - Tile rendering
 * - Tile collision detection
 * - Different tile types (grass, wall, water, etc.)
 *
 * Tiles are the building blocks of the game world!
 */

#ifndef TILEMAP_H
#define TILEMAP_H

#include <SFML/Graphics.hpp>
#include <vector>

// Tile types - each tile has different properties and appearance
enum class TileType {
    GRASS,      // Walkable grass tile
    DIRT,       // Walkable dirt path
    WATER,      // Non-walkable water
    WALL,       // Non-walkable wall/obstacle
    STONE       // Non-walkable stone
};

class TileMap
{
public:
    // Constructor - creates a tile map with specified dimensions
    // width: Number of tiles wide
    // height: Number of tiles tall
    // tileSize: Size of each tile in pixels (default 32x32)
    TileMap(int width, int height, int tileSize = 32);

    // Set a tile at grid position (x, y) to a specific type
    void setTile(int x, int y, TileType type);

    // Get the tile type at grid position (x, y)
    TileType getTile(int x, int y) const;

    // Check if a tile is walkable (not a wall/water/obstacle)
    bool isWalkable(int x, int y) const;

    // Convert world coordinates to tile grid coordinates
    sf::Vector2i worldToTile(float worldX, float worldY) const;

    // Convert tile grid coordinates to world coordinates
    sf::Vector2f tileToWorld(int tileX, int tileY) const;

    // Check if a rectangle collides with any non-walkable tiles
    // Used for player/entity collision with the map
    bool checkCollision(const sf::FloatRect& bounds) const;

    // Get the bounds of the entire map in world coordinates
    sf::FloatRect getBounds() const;

    // Render the tile map to the window
    void render(sf::RenderWindow& window);

    // Get tile size
    int getTileSize() const { return m_tileSize; }

    // Get map dimensions (in tiles)
    int getWidth() const { return m_width; }
    int getHeight() const { return m_height; }

private:
    // Get color for a specific tile type (for rendering)
    sf::Color getTileColor(TileType type) const;

    // Check if tile coordinates are within map bounds
    bool isValidTile(int x, int y) const;

    // Map dimensions (in tiles)
    int m_width;
    int m_height;

    // Tile size in pixels
    int m_tileSize;

    // 2D grid of tiles (stored as 1D vector for efficiency)
    // Access: m_tiles[y * m_width + x]
    std::vector<TileType> m_tiles;

    // Vertex array for efficient rendering
    sf::VertexArray m_vertices;

    // Flag to track if vertices need updating
    bool m_needsUpdate;
};

#endif // TILEMAP_H
