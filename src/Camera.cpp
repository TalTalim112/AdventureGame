#include "Camera.h"
#include <algorithm>
#include <cmath>

Camera::Camera(float viewportWidth, float viewportHeight)
    : m_position(0.f, 0.f)
    , m_viewportSize(viewportWidth, viewportHeight)
    , m_deadzoneSize(100.f, 100.f)  // Default deadzone: 100x100 pixels
    , m_lerpSpeed(0.15f)             // Default smooth lerp speed
    , m_worldBounds(0.f, 0.f, 0.f, 0.f)
    , m_hasWorldBounds(false)
{
    // Initialize view with viewport size
    m_view.setSize(m_viewportSize);
    m_view.setCenter(m_position);
}

void Camera::update(const sf::Vector2f& targetPosition, float deltaTime) {
    // Apply deadzone logic to get desired camera position
    sf::Vector2f desiredPosition = applyDeadzone(targetPosition);

    // Smooth interpolation (lerp) toward desired position
    // This creates natural camera movement instead of instant snapping
    float lerpFactor = std::min(1.f, m_lerpSpeed * deltaTime * 60.f);
    m_position.x += (desiredPosition.x - m_position.x) * lerpFactor;
    m_position.y += (desiredPosition.y - m_position.y) * lerpFactor;

    // Clamp camera to world bounds to prevent showing void
    if (m_hasWorldBounds) {
        clampToWorldBounds();
    }

    // Update SFML view with new camera position
    m_view.setCenter(m_position);
}

void Camera::setWorldBounds(const sf::FloatRect& worldBounds) {
    m_worldBounds = worldBounds;
    m_hasWorldBounds = true;
}

sf::View Camera::getView() const {
    return m_view;
}

sf::Vector2f Camera::getPosition() const {
    return m_position;
}

void Camera::setPosition(const sf::Vector2f& position) {
    m_position = position;

    // Clamp immediately if world bounds are set
    if (m_hasWorldBounds) {
        clampToWorldBounds();
    }

    m_view.setCenter(m_position);
}

void Camera::setDeadzone(float width, float height) {
    m_deadzoneSize = sf::Vector2f(width, height);
}

void Camera::setLerpSpeed(float speed) {
    m_lerpSpeed = std::max(0.f, std::min(1.f, speed));  // Clamp to [0, 1]
}

sf::Vector2f Camera::worldToScreen(const sf::Vector2f& worldPos) const {
    // Convert world position to screen position
    // Screen center is at camera position
    sf::Vector2f offset = worldPos - m_position;
    sf::Vector2f screenCenter = m_viewportSize * 0.5f;
    return screenCenter + offset;
}

sf::Vector2f Camera::screenToWorld(const sf::Vector2f& screenPos) const {
    // Convert screen position to world position
    sf::Vector2f screenCenter = m_viewportSize * 0.5f;
    sf::Vector2f offset = screenPos - screenCenter;
    return m_position + offset;
}

void Camera::clampToWorldBounds() {
    // Calculate the camera's viewport edges in world space
    float halfViewWidth = m_viewportSize.x * 0.5f;
    float halfViewHeight = m_viewportSize.y * 0.5f;

    // Clamp camera position so viewport stays within world bounds
    // Left edge: camera.x - halfViewWidth >= worldBounds.left
    // Right edge: camera.x + halfViewWidth <= worldBounds.right
    // Top edge: camera.y - halfViewHeight >= worldBounds.top
    // Bottom edge: camera.y + halfViewHeight <= worldBounds.bottom

    float minX = m_worldBounds.left + halfViewWidth;
    float maxX = m_worldBounds.left + m_worldBounds.width - halfViewWidth;
    float minY = m_worldBounds.top + halfViewHeight;
    float maxY = m_worldBounds.top + m_worldBounds.height - halfViewHeight;

    // Handle case where world is smaller than viewport
    // In this case, center the camera on the world
    if (m_worldBounds.width < m_viewportSize.x) {
        m_position.x = m_worldBounds.left + m_worldBounds.width * 0.5f;
    } else {
        m_position.x = std::max(minX, std::min(m_position.x, maxX));
    }

    if (m_worldBounds.height < m_viewportSize.y) {
        m_position.y = m_worldBounds.top + m_worldBounds.height * 0.5f;
    } else {
        m_position.y = std::max(minY, std::min(m_position.y, maxY));
    }
}

sf::Vector2f Camera::applyDeadzone(const sf::Vector2f& targetPosition) const {
    // Deadzone logic: target can move within a rectangle around camera
    // before the camera starts following

    // Calculate deadzone boundaries (centered on camera)
    float halfDeadzoneWidth = m_deadzoneSize.x * 0.5f;
    float halfDeadzoneHeight = m_deadzoneSize.y * 0.5f;

    sf::FloatRect deadzone(
        m_position.x - halfDeadzoneWidth,
        m_position.y - halfDeadzoneHeight,
        m_deadzoneSize.x,
        m_deadzoneSize.y
    );

    // Desired camera position starts as current position
    sf::Vector2f desired = m_position;

    // If target is outside deadzone on X axis, move camera
    if (targetPosition.x < deadzone.left) {
        desired.x = targetPosition.x + halfDeadzoneWidth;
    } else if (targetPosition.x > deadzone.left + deadzone.width) {
        desired.x = targetPosition.x - halfDeadzoneWidth;
    }

    // If target is outside deadzone on Y axis, move camera
    if (targetPosition.y < deadzone.top) {
        desired.y = targetPosition.y + halfDeadzoneHeight;
    } else if (targetPosition.y > deadzone.top + deadzone.height) {
        desired.y = targetPosition.y - halfDeadzoneHeight;
    }

    return desired;
}
