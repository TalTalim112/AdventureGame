#ifndef CAMERA_H
#define CAMERA_H

#include <SFML/Graphics.hpp>

/**
 * Camera System with Deadzone and World Bounds
 *
 * The camera follows a target (player) with smooth movement and prevents
 * showing areas outside the world boundaries. Features:
 * - Deadzone: target can move freely within center area before camera moves
 * - Smooth lerping: camera interpolates to new position for natural feel
 * - World bounds clamping: prevents showing void beyond map edges
 * - Viewport management: handles world-to-screen coordinate conversion
 */
class Camera {
public:
    /**
     * Constructs a camera with viewport dimensions
     * @param viewportWidth Width of the visible area (window width)
     * @param viewportHeight Height of the visible area (window height)
     */
    Camera(float viewportWidth, float viewportHeight);

    /**
     * Updates camera position to follow target with deadzone logic
     * @param targetPosition The position to follow (usually player center)
     * @param deltaTime Time since last frame for smooth interpolation
     */
    void update(const sf::Vector2f& targetPosition, float deltaTime);

    /**
     * Sets the world boundaries to prevent camera from showing outside world
     * @param worldBounds Rectangle defining the valid world area
     */
    void setWorldBounds(const sf::FloatRect& worldBounds);

    /**
     * Gets the SFML view object for rendering
     * @return sf::View configured with camera position and viewport
     */
    sf::View getView() const;

    /**
     * Gets the camera's current center position in world coordinates
     * @return Vector2f representing camera center position
     */
    sf::Vector2f getPosition() const;

    /**
     * Sets camera position directly (useful for initialization)
     * @param position New camera center position
     */
    void setPosition(const sf::Vector2f& position);

    /**
     * Sets the deadzone size (area where target can move without camera moving)
     * @param width Deadzone width in pixels
     * @param height Deadzone height in pixels
     */
    void setDeadzone(float width, float height);

    /**
     * Sets the camera's lerp speed for smooth movement
     * @param speed Interpolation factor (0 = no movement, 1 = instant)
     *              Recommended: 0.1 to 0.3 for smooth feel
     */
    void setLerpSpeed(float speed);

    /**
     * Converts world coordinates to screen coordinates
     * @param worldPos Position in world space
     * @return Position in screen space
     */
    sf::Vector2f worldToScreen(const sf::Vector2f& worldPos) const;

    /**
     * Converts screen coordinates to world coordinates
     * @param screenPos Position in screen space
     * @return Position in world space
     */
    sf::Vector2f screenToWorld(const sf::Vector2f& screenPos) const;

private:
    sf::View m_view;                    // SFML view for rendering
    sf::Vector2f m_position;            // Current camera center position
    sf::Vector2f m_viewportSize;        // Size of visible area
    sf::Vector2f m_deadzoneSize;        // Size of deadzone rectangle
    float m_lerpSpeed;                  // Interpolation speed (0-1)
    sf::FloatRect m_worldBounds;        // World boundaries
    bool m_hasWorldBounds;              // Whether world bounds are set

    /**
     * Clamps camera position to stay within world bounds
     * Ensures the viewport doesn't show areas outside the world
     */
    void clampToWorldBounds();

    /**
     * Applies deadzone logic to determine if camera should move
     * @param targetPosition Position to follow
     * @return Desired camera position after deadzone calculation
     */
    sf::Vector2f applyDeadzone(const sf::Vector2f& targetPosition) const;
};

#endif // CAMERA_H
