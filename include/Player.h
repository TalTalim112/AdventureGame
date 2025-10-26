/*
 * Player.h - Player Character Class
 *
 * This class represents the player character.
 * It handles:
 * - Player position and appearance
 * - Movement logic
 * - Drawing the player on screen
 *
 * This keeps our player code separate from the main game loop,
 * making it easier to add features later!
 */

#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

// Forward declaration to avoid circular dependency
class TileMap;

class Player
{
public:
    // Constructor - creates a new player at the specified position
    Player(float startX, float startY);

    // Update the player (handle movement, animations, etc.)
    // deltaTime = time since last frame (for smooth movement)
    void update(float deltaTime);

    // Draw the player to the window
    void render(sf::RenderWindow& window);

    // Handle keyboard input for movement
    void handleInput();

    // Get the player's current position
    sf::Vector2f getPosition() const;

    // Set the player's position (useful for collision handling later)
    void setPosition(float x, float y);

    // Get the player's bounding box for collision detection
    sf::FloatRect getBounds() const;

    // Get the player's center position (useful for camera targeting)
    sf::Vector2f getCenter() const;

    // Set world boundaries (player can't leave these bounds)
    void setWorldBounds(const sf::FloatRect& bounds);

    // Set tile map for tile-based collision (optional)
    void setTileMap(TileMap* tileMap);

private:
    // Visual representation of the player
    // For now it's a rectangle, but we can easily swap for a sprite later
    sf::RectangleShape m_shape;

    // Player stats
    float m_moveSpeed;       // Base walking speed
    float m_runSpeed;        // Running speed (when SHIFT held)
    bool m_isRunning;        // Whether player is currently running

    // Movement direction for this frame
    sf::Vector2f m_velocity;

    // World boundaries (player stays within these bounds)
    sf::FloatRect m_worldBounds;
    bool m_hasBounds;  // Whether boundaries are set

    // Tile map for tile-based collision (optional, can be nullptr)
    TileMap* m_tileMap;
};

#endif // PLAYER_H
