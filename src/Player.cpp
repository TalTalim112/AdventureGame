/*
 * Player.cpp - Player Character Implementation
 *
 * This file implements all the Player class methods defined in Player.h
 */

#include "Player.h"
#include <iostream>
#include <cmath>

// Constructor - initialize the player
Player::Player(float startX, float startY)
    : m_moveSpeed(200.0f),  // 200 pixels per second
      m_velocity(0.0f, 0.0f)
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
    // Move the player based on velocity and speed
    // deltaTime makes movement frame-rate independent
    // (same speed on fast and slow computers)
    m_shape.move(m_velocity.x * m_moveSpeed * deltaTime,
                 m_velocity.y * m_moveSpeed * deltaTime);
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
