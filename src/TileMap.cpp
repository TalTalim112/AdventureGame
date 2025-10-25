/*
 * TileMap.cpp - Tile-Based World Map Implementation
 *
 * This file implements the TileMap class for grid-based world representation.
 */

#include "TileMap.h"
#include <iostream>

// Constructor - initialize the tile map
TileMap::TileMap(int width, int height, int tileSize)
    : m_width(width),
      m_height(height),
      m_tileSize(tileSize),
      m_needsUpdate(true)
{
    // Allocate the tile grid (initialize all to GRASS)
    m_tiles.resize(m_width * m_height, TileType::GRASS);

    // Set up vertex array for rendering
    // Each tile = 4 vertices (quad), total = width * height * 4
    m_vertices.setPrimitiveType(sf::Quads);
    m_vertices.resize(m_width * m_height * 4);

    std::cout << "TileMap created: " << m_width << "x" << m_height
              << " tiles (" << m_width * m_tileSize << "x" << m_height * m_tileSize
              << " pixels)" << std::endl;
}

// Set a tile at grid position
void TileMap::setTile(int x, int y, TileType type)
{
    if (!isValidTile(x, y)) {
        std::cerr << "Warning: Attempted to set invalid tile at (" << x << ", " << y << ")" << std::endl;
        return;
    }

    // Update tile data
    m_tiles[y * m_width + x] = type;

    // Mark vertices as needing update
    m_needsUpdate = true;
}

// Get tile type at grid position
TileType TileMap::getTile(int x, int y) const
{
    if (!isValidTile(x, y)) {
        return TileType::WALL;  // Out of bounds = wall (non-walkable)
    }

    return m_tiles[y * m_width + x];
}

// Check if a tile is walkable
bool TileMap::isWalkable(int x, int y) const
{
    TileType type = getTile(x, y);

    // Define which tiles are walkable
    switch (type) {
        case TileType::GRASS:
        case TileType::DIRT:
            return true;

        case TileType::WALL:
        case TileType::WATER:
        case TileType::STONE:
            return false;

        default:
            return false;
    }
}

// Convert world coordinates to tile coordinates
sf::Vector2i TileMap::worldToTile(float worldX, float worldY) const
{
    return sf::Vector2i(
        static_cast<int>(worldX / m_tileSize),
        static_cast<int>(worldY / m_tileSize)
    );
}

// Convert tile coordinates to world coordinates (top-left of tile)
sf::Vector2f TileMap::tileToWorld(int tileX, int tileY) const
{
    return sf::Vector2f(
        static_cast<float>(tileX * m_tileSize),
        static_cast<float>(tileY * m_tileSize)
    );
}

// Check if a rectangle collides with any non-walkable tiles
bool TileMap::checkCollision(const sf::FloatRect& bounds) const
{
    // Get the tile coordinates of the rectangle's corners
    int left = static_cast<int>(bounds.left / m_tileSize);
    int right = static_cast<int>((bounds.left + bounds.width) / m_tileSize);
    int top = static_cast<int>(bounds.top / m_tileSize);
    int bottom = static_cast<int>((bounds.top + bounds.height) / m_tileSize);

    // Check all tiles the rectangle overlaps
    for (int y = top; y <= bottom; y++) {
        for (int x = left; x <= right; x++) {
            if (!isWalkable(x, y)) {
                return true;  // Collision detected!
            }
        }
    }

    return false;  // No collision
}

// Get the bounds of the entire map
sf::FloatRect TileMap::getBounds() const
{
    return sf::FloatRect(
        0.0f,
        0.0f,
        static_cast<float>(m_width * m_tileSize),
        static_cast<float>(m_height * m_tileSize)
    );
}

// Render the tile map
void TileMap::render(sf::RenderWindow& window)
{
    // Update vertex array if tiles have changed
    if (m_needsUpdate) {
        for (int y = 0; y < m_height; y++) {
            for (int x = 0; x < m_width; x++) {
                // Get tile type
                TileType type = getTile(x, y);

                // Get tile color
                sf::Color color = getTileColor(type);

                // Calculate vertex index (4 vertices per tile)
                int vertexIndex = (y * m_width + x) * 4;

                // Calculate world position
                float worldX = static_cast<float>(x * m_tileSize);
                float worldY = static_cast<float>(y * m_tileSize);

                // Define the quad (4 vertices)
                m_vertices[vertexIndex + 0].position = sf::Vector2f(worldX, worldY);
                m_vertices[vertexIndex + 1].position = sf::Vector2f(worldX + m_tileSize, worldY);
                m_vertices[vertexIndex + 2].position = sf::Vector2f(worldX + m_tileSize, worldY + m_tileSize);
                m_vertices[vertexIndex + 3].position = sf::Vector2f(worldX, worldY + m_tileSize);

                // Set color for all vertices
                m_vertices[vertexIndex + 0].color = color;
                m_vertices[vertexIndex + 1].color = color;
                m_vertices[vertexIndex + 2].color = color;
                m_vertices[vertexIndex + 3].color = color;
            }
        }

        m_needsUpdate = false;
    }

    // Draw all tiles in one draw call (very efficient!)
    window.draw(m_vertices);
}

// Get color for tile type
sf::Color TileMap::getTileColor(TileType type) const
{
    switch (type) {
        case TileType::GRASS:
            return sf::Color(34, 139, 34);   // Forest green

        case TileType::DIRT:
            return sf::Color(139, 90, 43);   // Brown

        case TileType::WATER:
            return sf::Color(65, 105, 225);  // Royal blue

        case TileType::WALL:
            return sf::Color(105, 105, 105); // Dark gray

        case TileType::STONE:
            return sf::Color(128, 128, 128); // Gray

        default:
            return sf::Color::Magenta;       // Error color
    }
}

// Check if tile coordinates are valid
bool TileMap::isValidTile(int x, int y) const
{
    return (x >= 0 && x < m_width && y >= 0 && y < m_height);
}
