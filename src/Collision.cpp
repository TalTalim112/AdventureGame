/*
 * Collision.cpp - Collision Detection Implementation
 *
 * Implements various collision detection algorithms.
 */

#include "Collision.h"
#include <algorithm>  // For std::min, std::max, std::clamp
#include <cmath>      // For std::abs

// AABB (Axis-Aligned Bounding Box) Collision
// This is the most common 2D collision detection method
bool Collision::checkAABB(const sf::FloatRect& rect1, const sf::FloatRect& rect2)
{
    // Two rectangles collide if they overlap on BOTH X and Y axes

    // Check X-axis overlap
    bool xOverlap = (rect1.left < rect2.left + rect2.width) &&
                    (rect1.left + rect1.width > rect2.left);

    // Check Y-axis overlap
    bool yOverlap = (rect1.top < rect2.top + rect2.height) &&
                    (rect1.top + rect1.height > rect2.top);

    // Collision only if both axes overlap
    return xOverlap && yOverlap;
}

// Check if a point is inside a rectangle
bool Collision::checkPointInRect(const sf::Vector2f& point, const sf::FloatRect& rect)
{
    return (point.x >= rect.left &&
            point.x <= rect.left + rect.width &&
            point.y >= rect.top &&
            point.y <= rect.top + rect.height);
}

// Check if a rectangle is completely within bounds
bool Collision::checkWithinBounds(const sf::FloatRect& rect, const sf::FloatRect& bounds)
{
    // Check all four corners are inside bounds
    return (rect.left >= bounds.left &&
            rect.top >= bounds.top &&
            rect.left + rect.width <= bounds.left + bounds.width &&
            rect.top + rect.height <= bounds.top + bounds.height);
}

// Clamp a rectangle to stay within bounds
// Returns the corrected position
sf::Vector2f Collision::clampToBounds(const sf::FloatRect& rect, const sf::FloatRect& bounds)
{
    sf::Vector2f clampedPosition;

    // Clamp X position
    // Can't go past left edge
    clampedPosition.x = std::max(rect.left, bounds.left);

    // Can't go past right edge (account for rectangle width)
    clampedPosition.x = std::min(clampedPosition.x,
                                  bounds.left + bounds.width - rect.width);

    // Clamp Y position
    // Can't go past top edge
    clampedPosition.y = std::max(rect.top, bounds.top);

    // Can't go past bottom edge (account for rectangle height)
    clampedPosition.y = std::min(clampedPosition.y,
                                  bounds.top + bounds.height - rect.height);

    return clampedPosition;
}

// Calculate how much two rectangles are overlapping
// Useful for collision response (pushing objects apart)
sf::Vector2f Collision::getOverlap(const sf::FloatRect& rect1, const sf::FloatRect& rect2)
{
    sf::Vector2f overlap(0.0f, 0.0f);

    // Only calculate if they're actually colliding
    if (!checkAABB(rect1, rect2)) {
        return overlap;  // No overlap
    }

    // Calculate overlap on X-axis
    float left1 = rect1.left;
    float right1 = rect1.left + rect1.width;
    float left2 = rect2.left;
    float right2 = rect2.left + rect2.width;

    // X overlap is the minimum of the two possible overlaps
    float xOverlapLeft = right1 - left2;   // rect1 overlapping from left
    float xOverlapRight = right2 - left1;  // rect1 overlapping from right
    overlap.x = std::min(xOverlapLeft, xOverlapRight);

    // Calculate overlap on Y-axis
    float top1 = rect1.top;
    float bottom1 = rect1.top + rect1.height;
    float top2 = rect2.top;
    float bottom2 = rect2.top + rect2.height;

    // Y overlap is the minimum of the two possible overlaps
    float yOverlapTop = bottom1 - top2;    // rect1 overlapping from top
    float yOverlapBottom = bottom2 - top1; // rect1 overlapping from bottom
    overlap.y = std::min(yOverlapTop, yOverlapBottom);

    return overlap;
}
