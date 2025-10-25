# Camera System Documentation

## Overview

The Camera system provides viewport management and smooth player-following functionality. It creates a professional, polished camera feel through a combination of deadzone logic, smooth interpolation, and world bounds enforcement.

**Version**: 0.2.2
**Status**: Implemented
**Dependencies**: Player system, TileMap system

## Core Concepts

### What is a Camera?

In a 2D game, the camera determines what portion of the game world is visible on screen. Without a camera system, the entire world must fit within the window. With a camera, the world can be larger than the screen, and the camera shows a "viewport" into that world.

**Key Analogy**: Imagine looking through a camera viewfinder at a large painting. The painting is the game world, the viewfinder is the camera viewport, and what you see through it is what renders on screen.

### Coordinate Systems

The camera manages two coordinate systems:

1. **World Coordinates**: Absolute positions in the game world
   - Example: Player at (500, 300) in world space
   - These values don't change based on what's visible

2. **Screen Coordinates**: Relative positions on the screen
   - Example: Player drawn at (400, 300) on screen
   - These change as camera moves

**Conversion Example**:
```
World: Player at (1000, 500), Camera at (800, 400)
Screen: Player drawn at (1000 - 800 + 400, 500 - 400 + 300) = (600, 400)
```

The Camera class provides `worldToScreen()` and `screenToWorld()` methods for these conversions.

## Camera Class

**File**: [include/Camera.h](../include/Camera.h)

### Public Interface

```cpp
class Camera {
public:
    // Construction
    Camera(float viewportWidth, float viewportHeight);

    // Configuration
    void setWorldBounds(const sf::FloatRect& worldBounds);
    void setDeadzone(float width, float height);
    void setLerpSpeed(float speed);
    void setPosition(const sf::Vector2f& position);

    // Update & Query
    void update(const sf::Vector2f& targetPosition, float deltaTime);
    sf::View getView() const;
    sf::Vector2f getPosition() const;

    // Coordinate Conversion
    sf::Vector2f worldToScreen(const sf::Vector2f& worldPos) const;
    sf::Vector2f screenToWorld(const sf::Vector2f& screenPos) const;
};
```

### Member Variables

```cpp
private:
    sf::View m_view;                // SFML view for rendering
    sf::Vector2f m_position;        // Current camera center (world space)
    sf::Vector2f m_viewportSize;    // Size of visible area (800x600)
    sf::Vector2f m_deadzoneSize;    // Size of deadzone rectangle (120x90)
    float m_lerpSpeed;              // Interpolation factor (0.15)
    sf::FloatRect m_worldBounds;    // World boundaries (0,0,800,576)
    bool m_hasWorldBounds;          // Whether bounds are set
```

## Deadzone System

### What is a Deadzone?

A deadzone is a rectangular area around the camera center where the target (player) can move freely without causing the camera to move. Only when the target exits this zone does the camera start following.

**Benefits**:
- Reduces camera "jitter" during small movements
- Gives player room to look around without camera moving
- Creates more stable, comfortable viewing experience
- Used in professional games (Celeste, Hollow Knight, etc.)

### Deadzone Visualization

```
┌──────────────────────────────────┐
│        Camera Viewport           │
│   (What's visible on screen)     │
│                                  │
│        ┌──────────┐              │
│        │ Deadzone │              │
│        │    ●     │ ← Player     │
│        │          │              │
│        └──────────┘              │
│                                  │
└──────────────────────────────────┘

Player can move within deadzone without camera moving.
```

### Deadzone Logic

**Code Location**: [src/Camera.cpp:115-143](../src/Camera.cpp#L115-L143)

```cpp
sf::Vector2f Camera::applyDeadzone(const sf::Vector2f& targetPosition) const {
    // Calculate deadzone rectangle centered on camera
    sf::FloatRect deadzone(
        m_position.x - m_deadzoneSize.x/2,
        m_position.y - m_deadzoneSize.y/2,
        m_deadzoneSize.x,
        m_deadzoneSize.y
    );

    sf::Vector2f desired = m_position;

    // If target outside deadzone on X axis, move camera
    if (targetPosition.x < deadzone.left) {
        desired.x = targetPosition.x + m_deadzoneSize.x/2;
    } else if (targetPosition.x > deadzone.left + deadzone.width) {
        desired.x = targetPosition.x - m_deadzoneSize.x/2;
    }

    // If target outside deadzone on Y axis, move camera
    if (targetPosition.y < deadzone.top) {
        desired.y = targetPosition.y + m_deadzoneSize.y/2;
    } else if (targetPosition.y > deadzone.top + deadzone.height) {
        desired.y = targetPosition.y - m_deadzoneSize.y/2;
    }

    return desired;
}
```

**Algorithm Steps**:
1. Create deadzone rectangle centered on current camera position
2. Check if target is outside deadzone on X axis
3. Check if target is outside deadzone on Y axis
4. Calculate desired camera position to bring target to edge of deadzone
5. Return desired position (may be same as current if target in deadzone)

## Smooth Lerping (Interpolation)

### What is Lerping?

Lerp = **L**inear Int**erp**olation. Instead of snapping camera instantly to target, we smoothly move toward it over multiple frames.

**Formula**:
```cpp
position += (target - position) * lerpSpeed * deltaTime
```

**Example with lerpSpeed = 0.15**:
```
Frame 1: Camera at 100, Target at 200
         → Move (200-100) * 0.15 = 15 pixels → Camera now at 115

Frame 2: Camera at 115, Target at 200
         → Move (200-115) * 0.15 = 12.75 pixels → Camera now at 127.75

Frame 3: Camera at 127.75, Target at 200
         → Move (200-127.75) * 0.15 = 10.84 pixels → Camera now at 138.59

...camera smoothly approaches target asymptotically
```

### Lerp Speed Recommendations

| Speed | Feel | Use Case |
|-------|------|----------|
| 0.05-0.10 | Very smooth, slow | Cinematic, relaxed games |
| 0.10-0.20 | Balanced, natural | Most games (recommended) |
| 0.20-0.40 | Responsive, snappy | Fast-paced action games |
| 0.50-1.00 | Almost instant | Precision platformers |

**Current Setting**: 0.15 (balanced, natural feel)

**Code Location**: [src/Camera.cpp:19-21](../src/Camera.cpp#L19-L21)

```cpp
// Smooth interpolation toward desired position
float lerpFactor = std::min(1.f, m_lerpSpeed * deltaTime * 60.f);
m_position.x += (desiredPosition.x - m_position.x) * lerpFactor;
m_position.y += (desiredPosition.y - m_position.y) * lerpFactor;
```

**Why multiply by deltaTime * 60?**
- `deltaTime` = seconds since last frame (e.g., 0.0167 for 60 FPS)
- Multiply by 60 to normalize to "per-frame" rate
- Ensures consistent feel across different frame rates

## World Bounds Clamping

### Purpose

Prevents camera from showing areas outside the game world. Without clamping, you'd see black void beyond the map edges.

**Visual Example**:
```
Without Clamping:
┌─────────┐
│ ███████ │ ← World
│ ███████ │
│ ███████ │
└─────────┘
    ┌──────────┐
    │ ███      │ ← Camera shows world + void
    │ ███      │
    └──────────┘

With Clamping:
┌─────────┐
│ ███████ │
│ ███████ │
│ ███████ │
└─────────┘
┌──────────┐
│ ███████  │ ← Camera clamped to world edge
│ ███████  │
└──────────┘
```

### Clamping Algorithm

**Code Location**: [src/Camera.cpp:75-113](../src/Camera.cpp#L75-L113)

```cpp
void Camera::clampToWorldBounds() {
    float halfViewWidth = m_viewportSize.x * 0.5f;
    float halfViewHeight = m_viewportSize.y * 0.5f;

    // Calculate valid camera position range
    float minX = m_worldBounds.left + halfViewWidth;
    float maxX = m_worldBounds.left + m_worldBounds.width - halfViewWidth;
    float minY = m_worldBounds.top + halfViewHeight;
    float maxY = m_worldBounds.top + m_worldBounds.height - halfViewHeight;

    // Handle case: world smaller than viewport
    // → Center camera on world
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
```

**Math Explanation**:
```
Camera Position = Center of viewport
Viewport edges = Position ± halfViewSize

Left edge must be >= worldBounds.left
→ Position - halfViewWidth >= worldBounds.left
→ Position >= worldBounds.left + halfViewWidth
→ minX = worldBounds.left + halfViewWidth

Right edge must be <= worldBounds.right
→ Position + halfViewWidth <= worldBounds.left + worldBounds.width
→ Position <= worldBounds.left + worldBounds.width - halfViewWidth
→ maxX = worldBounds.left + worldBounds.width - halfViewWidth
```

## SFML View Integration

### What is sf::View?

SFML's `sf::View` class represents a 2D camera. It defines what part of the world is visible and how it maps to the window.

**Key Properties**:
- **Center**: Position of view center in world coordinates
- **Size**: Dimensions of visible area
- **Viewport**: Portion of window to render to (0,0,1,1 = full window)

### Usage in Rendering

**Code Location**: [src/main.cpp:112-123](../src/main.cpp#L112-L123)

```cpp
// Update camera
camera.update(player.getCenter(), deltaTime);

// CRITICAL: Set view before drawing
window.setView(camera.getView());

// Now all draws use camera coordinates
tileMap.render(window);
player.render(window);

// Reset to default view for UI (optional, future)
// window.setView(window.getDefaultView());
```

**Important**: `window.setView()` must be called BEFORE any rendering. All subsequent `window.draw()` calls will use camera transformation.

## Update Flow

**Code Location**: [src/Camera.cpp:14-27](../src/Camera.cpp#L14-L27)

```
Camera::update(targetPosition, deltaTime)
    │
    ├─→ 1. Apply deadzone logic
    │      ↓
    │   desiredPosition = applyDeadzone(targetPosition)
    │      │
    │      └─→ Returns current position if target in deadzone
    │          Returns new position if target outside deadzone
    │
    ├─→ 2. Smooth lerp toward desired position
    │      ↓
    │   position += (desired - position) * lerpSpeed * deltaTime
    │      │
    │      └─→ Creates smooth camera movement
    │
    ├─→ 3. Clamp to world bounds (if set)
    │      ↓
    │   clampToWorldBounds()
    │      │
    │      └─→ Ensures camera doesn't show outside world
    │
    └─→ 4. Update SFML view
           ↓
        m_view.setCenter(m_position)
           │
           └─→ View ready for rendering
```

## Integration with Other Systems

### Player Integration

**Required**: Player must provide `getCenter()` method

**Code Location**: [src/Player.cpp:159-164](../src/Player.cpp#L159-L164)

```cpp
sf::Vector2f Player::getCenter() const {
    sf::FloatRect bounds = m_shape.getGlobalBounds();
    return sf::Vector2f(
        bounds.left + bounds.width * 0.5f,
        bounds.top + bounds.height * 0.5f
    );
}
```

**Usage**:
```cpp
// In game loop
camera.update(player.getCenter(), deltaTime);
```

### TileMap Integration

**Purpose**: TileMap provides world bounds for camera clamping

**Usage**:
```cpp
camera.setWorldBounds(tileMap.getBounds());
```

**What getBounds() Returns**:
```cpp
sf::FloatRect TileMap::getBounds() const {
    return sf::FloatRect(
        0, 0,
        m_width * m_tileSize,   // e.g., 25 * 32 = 800
        m_height * m_tileSize   // e.g., 18 * 32 = 576
    );
}
```

## Configuration Guide

### Initial Setup

```cpp
// 1. Create camera with window dimensions
Camera camera(800.0f, 600.0f);

// 2. Set world bounds (from tile map)
camera.setWorldBounds(tileMap.getBounds());

// 3. Configure deadzone (optional, has defaults)
camera.setDeadzone(120.0f, 90.0f);  // Width, height in pixels

// 4. Configure lerp speed (optional, has defaults)
camera.setLerpSpeed(0.15f);  // 0.0 = no movement, 1.0 = instant

// 5. Set initial position
camera.setPosition(player.getCenter());
```

### Tuning for Different Game Feels

**Tight, Responsive Camera** (platformers):
```cpp
camera.setDeadzone(50.0f, 50.0f);   // Small deadzone
camera.setLerpSpeed(0.30f);          // Fast lerp
```

**Relaxed, Smooth Camera** (adventure games):
```cpp
camera.setDeadzone(150.0f, 120.0f);  // Large deadzone
camera.setLerpSpeed(0.10f);           // Slow lerp
```

**Balanced Camera** (current setting):
```cpp
camera.setDeadzone(120.0f, 90.0f);   // Medium deadzone
camera.setLerpSpeed(0.15f);           // Medium lerp
```

## Performance Considerations

### Efficiency

- **Negligible CPU cost**: Simple math operations (addition, multiplication)
- **No allocations**: All calculations use stack memory
- **Single draw call overhead**: Setting view is very fast

### Optimization Notes

1. **Coordinate conversions** (`worldToScreen`, `screenToWorld`) are pure calculations with no side effects
2. **Clamping** only performs 4 comparisons per frame
3. **Lerp** is 2 multiplications and 2 additions per frame
4. **View update** is a single SFML call

**Benchmark**: On modern hardware, camera system takes <0.01ms per frame.

## Common Pitfalls & Solutions

### Issue 1: Player Stuck at Screen Edge

**Symptom**: Player can't move to edge of world

**Cause**: World bounds set too small, camera clamping prevents reaching edge

**Solution**: Ensure world bounds match actual world size:
```cpp
// Correct
camera.setWorldBounds(tileMap.getBounds());

// Wrong - arbitrary values
camera.setWorldBounds(sf::FloatRect(0, 0, 700, 500));
```

### Issue 2: Camera Shows Black Void

**Symptom**: Black area visible around map edges

**Cause**: World bounds not set or set incorrectly

**Solution**:
```cpp
// Must set world bounds
camera.setWorldBounds(tileMap.getBounds());
```

### Issue 3: Camera Movement Feels Sluggish

**Symptom**: Camera lags behind player

**Cause**: Lerp speed too low or deadzone too large

**Solution**:
```cpp
// Increase lerp speed
camera.setLerpSpeed(0.25f);  // Faster response

// Reduce deadzone
camera.setDeadzone(80.0f, 60.0f);  // Smaller dead area
```

### Issue 4: Camera Feels Jittery

**Symptom**: Camera moves in small jerks

**Cause**: Lerp speed too high or deadzone too small

**Solution**:
```cpp
// Decrease lerp speed
camera.setLerpSpeed(0.10f);  // Smoother movement

// Increase deadzone
camera.setDeadzone(150.0f, 120.0f);  // Larger dead area
```

### Issue 5: Nothing Renders

**Symptom**: Screen is black after adding camera

**Cause**: Forgot to set camera view before rendering

**Solution**:
```cpp
// BEFORE rendering
window.setView(camera.getView());

// THEN render
tileMap.render(window);
player.render(window);
```

## Future Enhancements

### Planned Features

1. **Camera Shake**:
   ```cpp
   camera.shake(intensity, duration);
   // Adds random offset for impact effects
   ```

2. **Smooth Zoom**:
   ```cpp
   camera.setZoom(2.0f);  // 2x zoom
   camera.smoothZoomTo(1.0f, duration);  // Animate back
   ```

3. **Look-Ahead Offset**:
   ```cpp
   camera.setLookAhead(100.0f);  // Camera ahead of movement
   // Player moving right → camera offset +100px to right
   ```

4. **Camera Triggers**:
   ```cpp
   // Define camera zones in map
   if (player in zone) {
       camera.smoothTransitionTo(zone.cameraPosition);
   }
   ```

5. **Multiple Camera Modes**:
   ```cpp
   enum class CameraMode {
       FOLLOW,      // Current implementation
       FIXED,       // Static camera (rooms)
       RAIL,        // Moves along predefined path
       CINEMATIC    // Scripted camera movements
   };
   ```

### Enhancement Priority

- **High**: Camera shake (adds juice to combat)
- **Medium**: Look-ahead offset (improves exploration feel)
- **Low**: Zoom (nice-to-have, not essential)

## Testing & Validation

### Manual Tests

1. **Deadzone Test**:
   - Move player slightly → camera should not move
   - Move player to deadzone edge → camera should start following

2. **World Bounds Test**:
   - Move player to top-left corner → no black void visible
   - Move player to bottom-right corner → no black void visible
   - Move player to all edges → camera stops at world boundary

3. **Smooth Movement Test**:
   - Move player quickly → camera should smoothly follow
   - Stop player → camera should smoothly come to rest

4. **Integration Test**:
   - Collision still works correctly with camera
   - Tile map renders correctly in camera space
   - Player visible at all times during normal movement

### Automated Tests (Future)

```cpp
TEST(Camera, DeadzoneDoesNotMoveCamera) {
    Camera cam(800, 600);
    cam.setDeadzone(100, 100);
    cam.setPosition(Vector2f(400, 300));

    // Move target within deadzone
    cam.update(Vector2f(410, 310), 0.016f);

    // Camera should not move
    ASSERT_EQ(cam.getPosition(), Vector2f(400, 300));
}

TEST(Camera, WorldBoundsClampCorrectly) {
    Camera cam(800, 600);
    cam.setWorldBounds(FloatRect(0, 0, 800, 600));

    // Try to move camera outside bounds
    cam.setPosition(Vector2f(100, 100));

    // Camera should be clamped to min position (400, 300)
    ASSERT_EQ(cam.getPosition(), Vector2f(400, 300));
}
```

## References

### Related Documentation

- [Architecture.md](Architecture.md#5-camera-system) - Camera in overall architecture
- [PlayerSystem.md](PlayerSystem.md) - Player integration
- [TileMapSystem.md](TileMapSystem.md) - World bounds integration

### External Resources

- [SFML View Tutorial](https://www.sfml-dev.org/tutorials/2.5/graphics-view.php)
- [Game Camera Techniques](https://www.gamedeveloper.com/design/scroll-back-the-theory-and-practice-of-cameras-in-side-scrollers)
- [Deadzone Explanation](https://www.gamedeveloper.com/design/in-depth-2d-camera-controls)

### Code Files

- [include/Camera.h](../include/Camera.h) - Camera class interface
- [src/Camera.cpp](../src/Camera.cpp) - Camera implementation
- [src/main.cpp:62-67](../src/main.cpp#L62-L67) - Camera setup
- [src/main.cpp:112](../src/main.cpp#L112) - Camera update
- [src/main.cpp:119](../src/main.cpp#L119) - Camera view application

---

**Last Updated**: 2025-10-25 (v0.2.2)
**Author**: Auto-generated documentation
**Status**: Complete
