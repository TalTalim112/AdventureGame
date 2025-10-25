/*
 * Collision.h - Collision Detection Utilities
 *
 * Provides collision detection functions for the game.
 * Handles:
 * - Rectangle vs Rectangle collision (AABB)
 * - Point vs Rectangle collision
 * - Boundary checking
 *
 * This is a utility class (all static methods) - no instances needed.
 */

#ifndef COLLISION_H
#define COLLISION_H

#include <SFML/Graphics.hpp>

class Collision
{
public:
    // Check if two rectangles overlap (Axis-Aligned Bounding Box collision)
    // Returns true if rect1 and rect2 are touching or overlapping
    static bool checkAABB(const sf::FloatRect& rect1, const sf::FloatRect& rect2);

    // Check if a point is inside a rectangle
    static bool checkPointInRect(const sf::Vector2f& point, const sf::FloatRect& rect);

    // Check if a rectangle is within bounds (useful for screen boundaries)
    // Returns true if rect is completely inside bounds
    static bool checkWithinBounds(const sf::FloatRect& rect, const sf::FloatRect& bounds);

    // Clamp a rectangle to stay within bounds (push it back inside)
    // Modifies position to keep rect within bounds
    static sf::Vector2f clampToBounds(const sf::FloatRect& rect, const sf::FloatRect& bounds);

    // Get collision depth/overlap between two rectangles
    // Returns how much they're overlapping (useful for collision response)
    static sf::Vector2f getOverlap(const sf::FloatRect& rect1, const sf::FloatRect& rect2);
};

#endif // COLLISION_H
