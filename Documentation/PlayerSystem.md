# Player System Documentation

## Overview

The Player system encapsulates all player-related functionality including movement, rendering, and state management. It's the player's avatar in the game world.

**Files**:
- [include/Player.h](../include/Player.h) - Class definition and interface
- [src/Player.cpp](../src/Player.cpp) - Implementation

## Class Architecture

### Class Diagram

```
┌─────────────────────────────────────────────────────┐
│                    Player                           │
├─────────────────────────────────────────────────────┤
│ Private Members:                                    │
│   - m_shape: sf::RectangleShape                     │
│   - m_moveSpeed: float                              │
│   - m_velocity: sf::Vector2f                        │
├─────────────────────────────────────────────────────┤
│ Public Methods:                                     │
│   + Player(startX, startY)                          │
│   + handleInput(): void                             │
│   + update(deltaTime): void                         │
│   + render(window): void                            │
│   + getPosition(): sf::Vector2f                     │
│   + setPosition(x, y): void                         │
└─────────────────────────────────────────────────────┘
```

### Responsibilities

| Responsibility | Methods | Details |
|----------------|---------|---------|
| **Input Handling** | `handleInput()` | Convert keyboard state to velocity |
| **Physics/Movement** | `update(deltaTime)` | Apply velocity to position |
| **Collision** | `getBounds()`, `setWorldBounds()` | Collision detection and boundary enforcement |
| **Rendering** | `render(window)` | Draw player to screen |
| **State Access** | `getPosition()`, `setPosition()` | Query/modify position |

## Data Members

### 1. m_shape (Visual Representation)

```cpp
sf::RectangleShape m_shape;
```

**Purpose**: The visual representation of the player

**Current**: 32x32 green rectangle
**Future**: Will hold a sprite instead

**Properties**:
- Size: 32x32 pixels (standard tile size)
- Color: Green (placeholder for sprite)
- Position: World coordinates

**Why RectangleShape?**
- Simple placeholder graphics
- Easy to test game logic without art
- Will swap to `sf::Sprite` when we have pixel art

### 2. m_moveSpeed (Movement Rate)

```cpp
float m_moveSpeed;  // Initialized to 200.0f
```

**Purpose**: How fast the player moves (in pixels per second)

**Value**: 200 pixels/second

**Calculation**:
```cpp
// At 60 FPS (deltaTime = 0.0167s)
distance_per_frame = 200 * 0.0167 = 3.34 pixels

// Over 1 second (60 frames)
total_distance = 3.34 * 60 = 200 pixels ✓
```

**Why 200?**
- Fast enough to feel responsive
- Slow enough for precise control
- Typical for 2D adventure games

**Tuning guide**:
- 100 px/s: Slow, methodical (puzzle game)
- 200 px/s: Normal (our current speed)
- 400 px/s: Fast (action game)
- 600 px/s: Very fast (bullet hell)

### 3. m_velocity (Direction Vector)

```cpp
sf::Vector2f m_velocity;  // (x, y) direction
```

**Purpose**: The direction the player wants to move this frame

**Range**: Each component is [-1, 1] after normalization

**Examples**:
```cpp
// Moving right
m_velocity = (1.0, 0.0)

// Moving up
m_velocity = (0.0, -1.0)  // Note: -Y is up in screen coordinates!

// Moving diagonally up-right (normalized)
m_velocity = (0.707, -0.707)  // magnitude = 1.0

// Not moving
m_velocity = (0.0, 0.0)
```

**Important**: This is a *unit vector* (magnitude 1.0) representing direction only. Speed comes from `m_moveSpeed`.

### 4. m_worldBounds (Collision Boundaries)

```cpp
sf::FloatRect m_worldBounds;
bool m_hasBounds;
```

**Purpose**: Defines the area the player cannot leave

**Values**:
- `m_worldBounds`: Rectangle defining valid play area
- `m_hasBounds`: Whether boundaries have been set

**Example**:
```cpp
// Set boundaries to match window
m_worldBounds = sf::FloatRect(0, 0, 800, 600);
m_hasBounds = true;

// Now player cannot move outside (0,0) to (800,600)
```

**Why separate flag?**
- Allows boundaries to be optional
- Player can exist without bounds (for testing)
- Can enable/disable boundary collision dynamically

**Added in**: Version 0.2.0

## Method Breakdown

### Constructor

**Location**: [src/Player.cpp:11-21](../src/Player.cpp#L11-L21)

```cpp
Player::Player(float startX, float startY)
    : m_moveSpeed(200.0f),
      m_velocity(0.0f, 0.0f)
{
    m_shape.setSize(sf::Vector2f(32.0f, 32.0f));
    m_shape.setFillColor(sf::Color::Green);
    m_shape.setPosition(startX, startY);

    std::cout << "Player created at position ("
              << startX << ", " << startY << ")" << std::endl;
}
```

**Initialization Order**:
1. **Member initializer list**: Sets `m_moveSpeed` and `m_velocity`
2. **Constructor body**: Configures the shape

**Why this order?**
- Member initializers run before constructor body
- More efficient (direct initialization vs assignment)
- Required for const members and references

**Parameters**:
- `startX`, `startY`: Initial spawn position in world coordinates

**Called from**: [src/main.cpp:25](../src/main.cpp#L25)

```cpp
Player player(400.0f - 16.0f, 300.0f - 16.0f);
// Centers player: screen center (400, 300) - half size (16, 16)
```

### handleInput() - Input Processing

**Location**: [src/Player.cpp:24-65](../src/Player.cpp#L24-L65)

```cpp
void Player::handleInput()
{
    // 1. Reset velocity
    m_velocity = sf::Vector2f(0.0f, 0.0f);

    // 2. Read keyboard state
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
    {
        m_velocity.y = -1.0f;  // Up
    }
    // ... other directions ...

    // 3. Normalize diagonal movement
    float length = std::sqrt(m_velocity.x * m_velocity.x +
                             m_velocity.y * m_velocity.y);
    if (length != 0.0f)
    {
        m_velocity.x /= length;
        m_velocity.y /= length;
    }
}
```

#### Step 1: Reset Velocity

```cpp
m_velocity = sf::Vector2f(0.0f, 0.0f);
```

**Why?**
- Each frame starts fresh
- If no keys pressed, player stops (no momentum)
- Prevents "sticky" movement from previous frame

#### Step 2: Read Keyboard State

```cpp
if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) ||
    sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
{
    m_velocity.y = -1.0f;  // Negative Y = up on screen
}
```

**Key points**:
- Uses `isKeyPressed()` not events (continuous input)
- Supports both WASD and Arrow keys
- Y-axis: Negative = up (screen coordinates)

**Input combinations**:
```cpp
W only:     velocity = ( 0, -1)   // Up
W + D:      velocity = ( 1, -1)   // Up-right (before normalization)
No keys:    velocity = ( 0,  0)   // Stationary
W + S:      velocity = ( 0,  0)   // Opposite keys cancel out
```

#### Step 3: Normalize Diagonal Movement

**The Problem**:

```
Without normalization:
  Right:      velocity = (1, 0),  magnitude = 1.0   ✓
  Up-Right:   velocity = (1, -1), magnitude = 1.414 ✗ (41% faster!)

With normalization:
  Right:      velocity = (1, 0),     magnitude = 1.0   ✓
  Up-Right:   velocity = (0.707, -0.707), magnitude = 1.0   ✓
```

**The Math**:

```cpp
// Calculate vector length (magnitude)
length = sqrt(x² + y²)

// Example: moving up-right
x = 1, y = -1
length = sqrt(1² + (-1)²) = sqrt(2) = 1.414

// Normalize: divide each component by length
x = 1.0 / 1.414 = 0.707
y = -1.0 / 1.414 = -0.707

// Verify magnitude is now 1.0
length = sqrt(0.707² + (-0.707²) = sqrt(0.5 + 0.5) = 1.0 ✓
```

**Location**: [src/Player.cpp:56-64](../src/Player.cpp#L56-L64)

```cpp
float length = std::sqrt(m_velocity.x * m_velocity.x +
                         m_velocity.y * m_velocity.y);
if (length != 0.0f)  // Avoid divide by zero!
{
    m_velocity.x /= length;
    m_velocity.y /= length;
}
```

**Why the zero check?**
- If no keys pressed: `velocity = (0, 0)`, `length = 0`
- Dividing by zero = crash!
- If length is zero, velocity stays (0, 0) anyway

**Visual Representation**:

```
Unnormalized diagonal movement:
    ↑ y = -1
    │╲
    │ ╲  ← Length = 1.414 (too fast!)
    │  ╲
    └───→ x = 1

Normalized diagonal movement:
    ↑ y = -0.707
    │╲
    │ ╲  ← Length = 1.0 (correct!)
    │  ╲
    └───→ x = 0.707
```

### update(deltaTime) - Movement Application

**Location**: [src/Player.cpp:71-93](../src/Player.cpp#L71-L93)

```cpp
void Player::update(float deltaTime)
{
    // Apply movement
    m_shape.move(
        m_velocity.x * m_moveSpeed * deltaTime,
        m_velocity.y * m_moveSpeed * deltaTime
    );

    // Apply boundary collision if bounds are set
    if (m_hasBounds)
    {
        sf::FloatRect playerBounds = getBounds();
        if (!Collision::checkWithinBounds(playerBounds, m_worldBounds))
        {
            // Clamp player position to stay within bounds
            sf::Vector2f clampedPos = Collision::clampToBounds(playerBounds, m_worldBounds);
            m_shape.setPosition(clampedPos);
        }
    }
}
```

**New in 0.2.0**: Boundary collision checking

**Movement Formula**:

```
displacement = direction × speed × time

displacement_x = m_velocity.x × m_moveSpeed × deltaTime
displacement_y = m_velocity.y × m_moveSpeed × deltaTime
```

**Example Calculation** (moving right):

```cpp
// Input
m_velocity   = (1.0, 0.0)     // Moving right
m_moveSpeed  = 200.0          // pixels/second
deltaTime    = 0.0167         // seconds (60 FPS)

// Calculation
displacement_x = 1.0 × 200.0 × 0.0167 = 3.34 pixels
displacement_y = 0.0 × 200.0 × 0.0167 = 0.0 pixels

// Result: Move 3.34 pixels to the right
```

**Example Calculation** (moving diagonally up-right):

```cpp
// Input
m_velocity   = (0.707, -0.707)  // Up-right (normalized)
m_moveSpeed  = 200.0            // pixels/second
deltaTime    = 0.0167           // seconds

// Calculation
displacement_x = 0.707 × 200.0 × 0.0167 = 2.36 pixels
displacement_y = -0.707 × 200.0 × 0.0167 = -2.36 pixels

// Result: Move 2.36 pixels right, 2.36 pixels up
// Total distance: sqrt(2.36² + 2.36²) = 3.34 pixels (same as cardinal!)
```

**Why sf::RectangleShape::move()?**

```cpp
// move() is relative (adds to current position)
m_shape.move(3.34, 0.0);
// If position was (100, 100), it's now (103.34, 100)

// vs setPosition() which is absolute
m_shape.setPosition(103.34, 100.0);
// Position is exactly (103.34, 100)
```

We use `move()` because:
- Simpler (don't need to get current position first)
- More intuitive (think in terms of displacement)
- Slightly more efficient

### render(window) - Drawing

**Location**: [src/Player.cpp:78-81](../src/Player.cpp#L78-L81)

```cpp
void Player::render(sf::RenderWindow& window)
{
    window.draw(m_shape);
}
```

**What happens**:
1. `m_shape` knows its position, size, color
2. SFML converts rectangle to pixels on screen
3. Pixels sent to GPU for rendering

**Why pass window by reference?**
```cpp
void render(sf::RenderWindow& window)  // ✓ Reference
void render(sf::RenderWindow window)   // ✗ Copy (expensive!)
```
- Windows are heavy objects
- Copying would duplicate entire OpenGL context
- Reference passes pointer (cheap)

**Future Enhancement** (with sprites):

```cpp
void Player::render(sf::RenderWindow& window)
{
    // Update sprite position to match hitbox
    m_sprite.setPosition(m_shape.getPosition());

    // Draw sprite (visual)
    window.draw(m_sprite);

    // Optionally draw hitbox for debugging
    #ifdef DEBUG
        window.draw(m_shape);  // Show collision box
    #endif
}
```

### getPosition() - Position Query

**Location**: [src/Player.cpp:84-87](../src/Player.cpp#L84-L87)

```cpp
sf::Vector2f Player::getPosition() const
{
    return m_shape.getPosition();
}
```

**Key details**:
- `const` method: Doesn't modify player state
- Returns by value (copying a Vector2f is cheap - just 2 floats)

**Use cases**:
```cpp
// Camera following
camera.centerOn(player.getPosition());

// Collision detection
if (distance(player.getPosition(), enemy.getPosition()) < 50) {
    // Collision!
}

// Quest checking
if (player.getPosition().x > 1000) {
    unlockArea("EastForest");
}
```

**Why const?**

```cpp
void someFunction(const Player& player) {
    auto pos = player.getPosition();  // ✓ Works
    player.update(deltaTime);         // ✗ Compile error (would modify)
}
```

- Allows calling on const references
- Compiler enforces "read-only" guarantee
- Good practice for getter methods

### setPosition(x, y) - Position Override

**Location**: [src/Player.cpp:90-93](../src/Player.cpp#L90-L93)

```cpp
void Player::setPosition(float x, float y)
{
    m_shape.setPosition(x, y);
}
```

**Use cases**:
```cpp
// Teleportation
player.setPosition(500, 300);

// Respawn
player.setPosition(spawnX, spawnY);

// Collision correction
if (colliding) {
    player.setPosition(previousX, previousY);  // Move back
}

// Door transitions
if (enteringDoor) {
    player.setPosition(doorExit.x, doorExit.y);
}
```

**vs move()**:

```cpp
// Absolute positioning
setPosition(100, 100);  // Position is exactly (100, 100)

// Relative positioning
move(10, 0);  // Position is (current + 10, current)
```

### getBounds() - Collision Query

**Location**: [src/Player.cpp:114-117](../src/Player.cpp#L114-L117)

**Added in**: Version 0.2.0

```cpp
sf::FloatRect Player::getBounds() const
{
    return m_shape.getGlobalBounds();
}
```

**Purpose**: Get the player's bounding box for collision detection

**Returns**: `sf::FloatRect` with:
- `left`: X position
- `top`: Y position
- `width`: Player width (32 pixels)
- `height`: Player height (32 pixels)

**Use cases**:
```cpp
// Check collision with obstacle
if (Collision::checkAABB(player.getBounds(), obstacle.getBounds())) {
    // Collision!
}

// Check if player is in trigger zone
if (Collision::checkAABB(player.getBounds(), triggerZone)) {
    activateTrigger();
}

// Get player position (alternative to getPosition())
sf::FloatRect bounds = player.getBounds();
float centerX = bounds.left + bounds.width / 2;
float centerY = bounds.top + bounds.height / 2;
```

**Why const?**
- Doesn't modify player state
- Can be called on const references
- Safe for collision queries

**Future**: When using sprites, this will return the sprite's bounding box

### setWorldBounds(bounds) - Set Collision Boundaries

**Location**: [src/Player.cpp:120-128](../src/Player.cpp#L120-L128)

**Added in**: Version 0.2.0

```cpp
void Player::setWorldBounds(const sf::FloatRect& bounds)
{
    m_worldBounds = bounds;
    m_hasBounds = true;

    std::cout << "World bounds set: (" << bounds.left << ", " << bounds.top
              << ") to (" << bounds.left + bounds.width << ", "
              << bounds.top + bounds.height << ")" << std::endl;
}
```

**Purpose**: Define the area the player cannot leave

**Parameters**:
- `bounds`: Rectangle defining valid play area

**Example**:
```cpp
// Constrain player to window
sf::FloatRect windowBounds(0, 0, 800, 600);
player.setWorldBounds(windowBounds);
// Player can now only move within (0,0) to (800,600)

// Constrain to specific area (e.g., a room)
sf::FloatRect roomBounds(100, 100, 400, 300);
player.setWorldBounds(roomBounds);
// Player constrained to room area
```

**Effect**:
- Enables boundary collision in `update()`
- Player automatically clamped to bounds every frame
- Can be changed at runtime (e.g., entering new room)

**Technical**:
- Sets `m_hasBounds = true` to enable collision
- Prints debug message to console
- Bounds checked every frame in `update()`

**Future Use**:
```cpp
// Different bounds for different areas
if (player.enteringForest()) {
    player.setWorldBounds(forestBounds);
} else if (player.enteringTown()) {
    player.setWorldBounds(townBounds);
}
```

### setTileMap(tileMap) - Enable Tile Collision

**Location**: [src/Player.cpp:157-167](../src/Player.cpp#L157-L167)

**Added in**: Version 0.2.1

```cpp
void Player::setTileMap(TileMap* tileMap)
{
    m_tileMap = tileMap;

    if (m_tileMap != nullptr) {
        std::cout << "Tile map collision enabled" << std::endl;
    } else {
        std::cout << "Tile map collision disabled" << std::endl;
    }
}
```

**Purpose**: Enable tile-based collision detection with a TileMap

**Parameters**:
- `tileMap`: Pointer to TileMap object (can be nullptr to disable)

**Example**:
```cpp
// Create tile map
TileMap tileMap(25, 18, 32);

// Enable tile collision for player
player.setTileMap(&tileMap);
// Player can now collide with walls, water, etc.

// Disable tile collision
player.setTileMap(nullptr);
// Player ignores tiles again
```

**How It Works**:
- Every frame in `update()`, if `m_tileMap` is set:
  - Try to move player
  - Check if new position collides with tiles
  - If collision, apply wall-sliding logic

**Wall-Sliding Logic** [src/Player.cpp:84-116](../src/Player.cpp#L84-116):
```cpp
// After moving, check collision
if (m_tileMap->checkCollision(getBounds())) {
    // Try X-only movement
    setPosition(newX, oldY);
    bool xValid = !colliding;

    // Try Y-only movement
    setPosition(oldX, newY);
    bool yValid = !colliding;

    // Use whichever works
    if (xValid) slideHorizontally();
    else if (yValid) slideVertically();
    else stop();
}
```

**Examples**:
```cpp
// Scenario 1: Moving right into wall
Input: Right key
Movement: (3, 0) pixels
Collision: YES (hit right wall)
X-only test: (3, 0) → COLLISION
Y-only test: (0, 0) → NO COLLISION
Result: Stop completely

// Scenario 2: Moving diagonally (right+up) into right wall
Input: Right+Up keys
Movement: (2.1, -2.1) pixels (normalized diagonal)
Collision: YES (hit right wall)
X-only test: (2.1, 0) → COLLISION (wall still blocks)
Y-only test: (0, -2.1) → NO COLLISION (up is free!)
Result: Slide up along the wall ✓

// Scenario 3: Moving into corner
Input: Right+Up keys
Collision: YES
X-only test: COLLISION (wall on right)
Y-only test: COLLISION (wall on top)
Result: Stop completely (corner = both blocked)
```

**Benefits**:
- Smooth wall sliding (no jarring stops)
- Maintains momentum in free direction
- Feels natural and responsive
- Common in 2D games (Zelda, Pokemon, etc.)

## Movement System Deep Dive

### Complete Movement Pipeline

```
Frame N:
  1. handleInput()
      Keyboard: W pressed
      ──→ m_velocity = (0, -1)

  2. update(deltaTime = 0.0167)
      displacement = (0, -1) × 200 × 0.0167 = (0, -3.34)
      ──→ m_shape.move(0, -3.34)
      ──→ position changes from (400, 300) to (400, 296.66)

  3. render(window)
      ──→ Draw rectangle at (400, 296.66)

Frame N+1:
  1. handleInput()
      Keyboard: W + D pressed
      Raw velocity = (1, -1)
      Normalize: (0.707, -0.707)
      ──→ m_velocity = (0.707, -0.707)

  2. update(deltaTime = 0.0167)
      displacement = (0.707, -0.707) × 200 × 0.0167 = (2.36, -2.36)
      ──→ m_shape.move(2.36, -2.36)
      ──→ position changes from (400, 296.66) to (402.36, 294.30)

  3. render(window)
      ──→ Draw rectangle at (402.36, 294.30)
```

### Coordinate System

**Screen Coordinates** (SFML default):

```
(0, 0) ────────→ +X
  │
  │
  │
  ↓
  +Y

Origin: Top-left corner
Right: +X
Down: +Y
Up: -Y (negative!)
```

**This is why**:
```cpp
m_velocity.y = -1.0f;  // UP (negative Y)
m_velocity.y = +1.0f;  // DOWN (positive Y)
```

**Future: World Coordinates**

When we add a camera:
```cpp
Screen space: What you see on monitor
World space:  Actual position in game world

Camera at (1000, 500):
  Player world position: (1200, 600)
  Player screen position: (200, 100)  // Relative to camera
```

### Movement Speed Tuning

**Current**: 200 pixels/second

**Reference speeds**:
```cpp
// Stardew Valley: ~128 px/s (relaxed)
// Undertale: ~200 px/s (our speed)
// Zelda ALTTP: ~256 px/s (brisk)
// Hotline Miami: ~400 px/s (frantic)
```

**How to tune**:
1. Test movement feel
2. Measure time to cross screen
3. Adjust for game pacing

**Formula**:
```
speed = screen_width / desired_crossing_time

Example:
  screen_width = 800 pixels
  crossing_time = 4 seconds
  speed = 800 / 4 = 200 px/s ✓ (our current value!)
```

## Future Enhancements

### 1. Animation System

```cpp
class Player {
private:
    sf::Sprite m_sprite;
    Animation m_walkUpAnim;
    Animation m_walkDownAnim;
    Animation m_walkLeftAnim;
    Animation m_walkRightAnim;
    Animation m_idleAnim;

    Direction m_facing;  // Which way player is looking

public:
    void update(float deltaTime) {
        // Update position
        m_shape.move(velocity * speed * deltaTime);

        // Update animation
        if (velocity == (0,0)) {
            m_idleAnim.play();
        } else {
            determineDirection(velocity);
            getWalkAnimation(m_facing).play();
        }

        m_sprite.setTextureRect(currentAnim.getFrame());
    }
};
```

### 2. Collision Detection

```cpp
void Player::update(float deltaTime) {
    // Store old position
    sf::Vector2f oldPos = m_shape.getPosition();

    // Try to move
    m_shape.move(velocity * speed * deltaTime);

    // Check collision
    if (collidesWithMap()) {
        // Revert to old position
        m_shape.setPosition(oldPos);
    }
}
```

### 3. State Machine

```cpp
enum class PlayerState {
    IDLE,
    WALKING,
    RUNNING,
    ATTACKING,
    HURT,
    DIALOGUE
};

class Player {
private:
    PlayerState m_state;

public:
    void update(float deltaTime) {
        switch (m_state) {
            case PlayerState::IDLE:
            case PlayerState::WALKING:
                handleInput();
                applyMovement(deltaTime);
                break;

            case PlayerState::ATTACKING:
                updateAttack(deltaTime);
                break;

            case PlayerState::DIALOGUE:
                // Can't move during dialogue
                break;
        }
    }
};
```

### 4. Inventory System

```cpp
class Player {
private:
    std::vector<Item> m_inventory;
    int m_health;
    int m_gold;

public:
    void addItem(Item item) {
        m_inventory.push_back(item);
    }

    bool hasItem(ItemType type) {
        return std::find_if(m_inventory.begin(), m_inventory.end(),
            [type](const Item& item) { return item.type == type; }
        ) != m_inventory.end();
    }
};
```

## Testing Guide

### Manual Tests

**Movement**:
- [ ] W moves up smoothly
- [ ] S moves down smoothly
- [ ] A moves left smoothly
- [ ] D moves right smoothly
- [ ] Diagonal movement is same speed as cardinal
- [ ] Player stops immediately when keys released
- [ ] No jittering or stuttering

**Edge Cases**:
- [ ] Pressing W+S simultaneously = no movement
- [ ] Pressing A+D simultaneously = no movement
- [ ] Rapid key mashing doesn't break movement
- [ ] Alt+Tab and return doesn't cause issues

### Unit Test Ideas (Future)

```cpp
TEST(PlayerTest, NormalizeDiagonal) {
    Player player(0, 0);

    // Simulate W+D pressed
    player.setVelocity(1.0f, -1.0f);
    player.normalizeVelocity();

    auto vel = player.getVelocity();
    float magnitude = std::sqrt(vel.x * vel.x + vel.y * vel.y);

    EXPECT_NEAR(magnitude, 1.0f, 0.001f);
}

TEST(PlayerTest, MovementWithDeltaTime) {
    Player player(0, 0);

    player.setVelocity(1.0f, 0.0f);  // Move right
    player.update(0.5f);  // Half second

    auto pos = player.getPosition();
    EXPECT_NEAR(pos.x, 100.0f, 0.1f);  // 200 px/s * 0.5s = 100px
}
```

## Performance Notes

**Current Performance**:
- Update time: <0.1ms
- Draw calls: 1 per player
- Memory: ~100 bytes (sf::RectangleShape + few floats)

**With Sprites**:
- Update time: <0.2ms (animation updates)
- Draw calls: Still 1 per player
- Memory: ~500 bytes (sf::Sprite + animation data)

**Bottleneck**: NOT the player system!
- Can easily support 1000+ player-like entities
- Future bottleneck will be tile rendering

## Common Bugs & Solutions

### Bug: Diagonal Movement Too Fast

**Symptom**: Player moves √2 faster diagonally

**Cause**: Forgot to normalize velocity

**Fix**: [src/Player.cpp:59-64](../src/Player.cpp#L59-L64)

### Bug: Movement Stutters

**Symptom**: Jerky movement

**Causes**:
1. Not using delta time
2. Framerate unlocked
3. Integer position (use float!)

**Fix**: Use `float` positions and delta time

### Bug: Player Drifts When No Keys Pressed

**Symptom**: Player keeps moving

**Cause**: Forgot to reset velocity each frame

**Fix**: [src/Player.cpp:27](../src/Player.cpp#L27) - Reset velocity

## Summary

The Player system:
- **Simple**: Clear responsibilities
- **Robust**: Handles edge cases (zero length, etc.)
- **Extensible**: Easy to add features
- **Performant**: Minimal overhead

Key principles:
- Vector normalization for consistent speed
- Delta time for frame-rate independence
- Separation of concerns (input → physics → rendering)

**Last Updated**: 2025-10-25 (Added TileMap Collision - setTileMap, wall sliding - v0.2.1)
