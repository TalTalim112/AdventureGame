/*
 * Player.cpp - Player Character Implementation
 *
 * This file implements all the Player class methods defined in Player.h
 */

#include "Player.h"
#include "Collision.h"
#include "TileMap.h"
#include <iostream>
#include <cmath>

// Constructor - initialize the player
Player::Player(float startX, float startY)
    : m_moveSpeed(200.0f),  // 200 pixels per second (walking)
      m_runSpeed(350.0f),   // 350 pixels per second (running)
      m_isRunning(false),   // Not running by default
      m_velocity(0.0f, 0.0f),
      m_hasBounds(false),   // No boundaries set by default
      m_tileMap(nullptr)    // No tile map by default
{
    // Set up the player's visual appearance
    m_shape.setSize(sf::Vector2f(32.0f, 32.0f));  // 32x32 pixel square
    m_shape.setFillColor(sf::Color::Green);        // Green color (like Link!)
    m_shape.setPosition(startX, startY);           // Starting position

    std::cout << "Player created at position (" << startX << ", " << startY << ")" << std::endl;
}

// Handle keyboard input for movement
void Player::handleInput()
{
    // Reset velocity each frame
    m_velocity = sf::Vector2f(0.0f, 0.0f);

    // Check if SHIFT is held for running
    m_isRunning = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);

    // Check which keys are pressed and set velocity accordingly
    // We use isKeyPressed (not events) for smooth continuous movement

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        m_velocity.y = -1.0f;  // Move up
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
    {
        m_velocity.y = 1.0f;   // Move down
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
    {
        m_velocity.x = -1.0f;  // Move left
    }

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
    {
        m_velocity.x = 1.0f;   // Move right
    }

    // Normalize diagonal movement so player doesn't move faster diagonally
    // Math explanation: If moving diagonally, the velocity vector is longer
    // We need to make it length 1.0 so speed is consistent
    float length = std::sqrt(m_velocity.x * m_velocity.x + m_velocity.y * m_velocity.y);
    if (length != 0.0f)
    {
        m_velocity.x /= length;
        m_velocity.y /= length;
    }
}

// Update the player's state
void Player::update(float deltaTime)
{
    // Store old position for collision response
    sf::Vector2f oldPosition = m_shape.getPosition();

    // Choose speed based on running state
    float currentSpeed = m_isRunning ? m_runSpeed : m_moveSpeed;

    // Move the player based on velocity and speed
    // deltaTime makes movement frame-rate independent
    // (same speed on fast and slow computers)
    m_shape.move(m_velocity.x * currentSpeed * deltaTime,
                 m_velocity.y * currentSpeed * deltaTime);

    // Check tile-based collision if tile map is set
    if (m_tileMap != nullptr)
    {
        if (m_tileMap->checkCollision(getBounds()))
        {
            // Collision detected! Try sliding along walls

            sf::Vector2f newPosition = m_shape.getPosition();

            // First, try keeping X movement and canceling Y
            m_shape.setPosition(newPosition.x, oldPosition.y);
            bool xValid = !m_tileMap->checkCollision(getBounds());

            // Then, try keeping Y movement and canceling X
            m_shape.setPosition(oldPosition.x, newPosition.y);
            bool yValid = !m_tileMap->checkCollision(getBounds());

            // Apply the best sliding option
            if (xValid && yValid) {
                // Both axes are individually valid, use X (arbitrary choice)
                m_shape.setPosition(newPosition.x, oldPosition.y);
            } else if (xValid) {
                // Only X movement is valid, slide along wall horizontally
                m_shape.setPosition(newPosition.x, oldPosition.y);
            } else if (yValid) {
                // Only Y movement is valid, slide along wall vertically
                m_shape.setPosition(oldPosition.x, newPosition.y);
            } else {
                // Neither works, stop completely
                m_shape.setPosition(oldPosition);
            }
        }
    }

    // Apply boundary collision if bounds are set
    if (m_hasBounds)
    {
        // Get current bounding box
        sf::FloatRect playerBounds = getBounds();

        // Check if player is outside world bounds
        if (!Collision::checkWithinBounds(playerBounds, m_worldBounds))
        {
            // Clamp player position to stay within bounds
            sf::Vector2f clampedPos = Collision::clampToBounds(playerBounds, m_worldBounds);
            m_shape.setPosition(clampedPos);
        }
    }
}

// Draw the player to the window
void Player::render(sf::RenderWindow& window)
{
    window.draw(m_shape);
}

// Get the player's current position
sf::Vector2f Player::getPosition() const
{
    return m_shape.getPosition();
}

// Set the player's position
void Player::setPosition(float x, float y)
{
    m_shape.setPosition(x, y);
}

// Get the player's bounding box (for collision detection)
sf::FloatRect Player::getBounds() const
{
    return m_shape.getGlobalBounds();
}

// Get the player's center position
sf::Vector2f Player::getCenter() const
{
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    return sf::Vector2f(bounds.left + bounds.width * 0.5f,
                       bounds.top + bounds.height * 0.5f);
}

// Set world boundaries that the player can't leave
void Player::setWorldBounds(const sf::FloatRect& bounds)
{
    m_worldBounds = bounds;
    m_hasBounds = true;

    std::cout << "World bounds set: (" << bounds.left << ", " << bounds.top
              << ") to (" << bounds.left + bounds.width << ", "
              << bounds.top + bounds.height << ")" << std::endl;
}

// Set tile map for tile-based collision
void Player::setTileMap(TileMap* tileMap)
{
    m_tileMap = tileMap;

    if (m_tileMap != nullptr) {
        std::cout << "Tile map collision enabled" << std::endl;
    } else {
        std::cout << "Tile map collision disabled" << std::endl;
    }
}
