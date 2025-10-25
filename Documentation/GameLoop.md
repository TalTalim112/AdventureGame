# Game Loop Documentation

## Overview

The game loop is the heartbeat of our game. It runs continuously until the player closes the window, executing three main phases each frame: **Event Handling**, **Update**, and **Render**.

## The Game Loop Cycle

```
┌──────────────────────────────────────────────┐
│          GAME LOOP ITERATION                  │
│                                              │
│  1. Calculate Delta Time                     │
│  2. Handle Events (window, keyboard, etc.)   │
│  3. Update Game State (movement, logic)      │
│  4. Render to Screen (draw everything)       │
│  5. Repeat                                   │
└──────────────────────────────────────────────┘
```

## Main Loop Structure

**Location**: [src/main.cpp:40-78](../src/main.cpp#L40-L78)

```cpp
while (window.isOpen())
{
    // Calculate time since last frame
    float deltaTime = clock.restart().asSeconds();

    // Phase 1: Event Handling
    sf::Event event;
    while (window.pollEvent(event))
    {
        // Process events...
    }

    // Phase 2: Update
    player.handleInput();
    player.update(deltaTime);

    // Phase 3: Render
    window.clear(backgroundColor);
    player.render(window);
    window.display();
}
```

## Phase 1: Delta Time Calculation

### What is Delta Time?

Delta time (Δt) is the elapsed time since the last frame, measured in seconds.

**Example**:
- At 60 FPS: deltaTime ≈ 0.0167 seconds (16.7 ms)
- At 30 FPS: deltaTime ≈ 0.0333 seconds (33.3 ms)
- At 144 FPS: deltaTime ≈ 0.0069 seconds (6.9 ms)

### Why Delta Time Matters

Without delta time:
```cpp
// BAD: Frame-rate dependent
position += velocity;  // Moves faster on high FPS systems!
```

With delta time:
```cpp
// GOOD: Frame-rate independent
position += velocity * deltaTime;  // Same speed on all systems!
```

### Implementation

**Location**: [src/main.cpp:43](../src/main.cpp#L43)

```cpp
sf::Clock clock;  // Created before game loop

while (window.isOpen())
{
    // Restart clock and get elapsed time since last restart
    float deltaTime = clock.restart().asSeconds();

    // deltaTime is now time since last frame in seconds
}
```

### How sf::Clock Works

```
Frame 1:
  clock.restart() ──→ 0.0167s (since last restart)

Frame 2:
  clock.restart() ──→ 0.0165s (slightly faster frame)

Frame 3:
  clock.restart() ──→ 0.0169s (slightly slower frame)

Frame 4:
  clock.restart() ──→ 0.0333s (lag spike! half FPS)
```

The clock automatically handles:
- Variable frame times
- FPS drops
- VSync on/off
- Different hardware speeds

### Delta Time Example

If player speed is 200 pixels/second:

```cpp
// At 60 FPS (deltaTime = 0.0167)
distance = 200 * 0.0167 = 3.34 pixels per frame

// At 30 FPS (deltaTime = 0.0333)
distance = 200 * 0.0333 = 6.66 pixels per frame

// Both achieve 200 pixels per second!
```

## Phase 2: Event Handling

### Event vs Polling

**Two ways to get input:**

#### Events (Discrete Actions)
```cpp
// Triggers ONCE when key is pressed
if (event.type == sf::Event::KeyPressed) {
    if (event.key.code == sf::Keyboard::Escape) {
        window.close();  // Menu toggle, inventory open, etc.
    }
}
```

**Use for**: Menu navigation, dialogue advancement, single actions

#### Polling (Continuous Actions)
```cpp
// True WHILE key is held down
if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
    moveUp();  // Continuous movement
}
```

**Use for**: Player movement, aiming, holding buttons

### Event Processing Loop

**Location**: [src/main.cpp:48-60](../src/main.cpp#L48-L60)

```cpp
sf::Event event;
while (window.pollEvent(event))  // Get all events this frame
{
    // Check event type
    switch (event.type)
    {
        case sf::Event::Closed:
            window.close();
            break;

        case sf::Event::KeyPressed:
            if (event.key.code == sf::Keyboard::Escape)
                window.close();
            break;

        // Future: Mouse clicks, window resize, etc.
    }
}
```

### Important: Event Queue

Events are stored in a **queue** (first-in-first-out):

```
User actions:          Event Queue:
1. Press W        ──→  [KeyPressed W]
2. Press Space    ──→  [KeyPressed W, KeyPressed Space]
3. Release W      ──→  [KeyPressed W, KeyPressed Space, KeyReleased W]

pollEvent() processes them one at a time:
  First call:  Gets KeyPressed W
  Second call: Gets KeyPressed Space
  Third call:  Gets KeyReleased W
  Fourth call: Returns false (queue empty)
```

**Critical**: Must call `pollEvent()` in a loop or events will pile up!

```cpp
// BAD - only processes 1 event per frame
if (window.pollEvent(event)) { ... }

// GOOD - processes all events per frame
while (window.pollEvent(event)) { ... }
```

### Event Types We'll Use

| Event Type | When It Fires | Use Case |
|------------|---------------|----------|
| `Closed` | Window X clicked | Quit game |
| `KeyPressed` | Key pressed down | Menu selection, dialogue |
| `KeyReleased` | Key released | Jump mechanics |
| `MouseButtonPressed` | Mouse clicked | Click to move, UI buttons |
| `TextEntered` | Character typed | Name entry, chat (future) |
| `Resized` | Window resized | Adjust camera/UI |

## Phase 3: Update

### Update Order Matters!

```cpp
// CORRECT ORDER:
1. Handle Input      ──→  player.handleInput()
2. Update Physics    ──→  player.update(deltaTime)
3. Check Collisions  ──→  checkCollisions() (future)
4. Update Game State ──→  updateQuests() (future)
5. Update Camera     ──→  camera.follow(player) (future)
```

**Why this order?**
- Input first: Latest player intent
- Physics second: Apply movement
- Collisions third: Correct invalid positions
- State fourth: React to new positions
- Camera last: Follow corrected player position

### Current Update Implementation

**Location**: [src/main.cpp:65-67](../src/main.cpp#L65-L67)

```cpp
// Get input state
player.handleInput();

// Update player with delta time
player.update(deltaTime);
```

### Player Update Breakdown

**Location**: [src/Player.cpp:24-75](../src/Player.cpp#L24-L75)

```cpp
// 1. handleInput() - Convert keyboard to velocity
m_velocity = sf::Vector2f(0, 0);
if (W pressed) m_velocity.y = -1;
if (S pressed) m_velocity.y = +1;
if (A pressed) m_velocity.x = -1;
if (D pressed) m_velocity.x = +1;

// Normalize for diagonal movement
if (length != 0) {
    m_velocity /= length;  // Now magnitude = 1
}

// 2. update(deltaTime) - Apply velocity to position
m_shape.move(
    m_velocity.x * m_moveSpeed * deltaTime,
    m_velocity.y * m_moveSpeed * deltaTime
);
```

### Update Timing Budget

At 60 FPS, each frame has **16.67ms** total:

```
Target frame breakdown:
- Event handling:    1ms
- Update logic:      5ms
- Render:           10ms
- OS/overhead:      0.67ms
Total:              16.67ms (60 FPS)
```

If update takes too long:
```
Update takes 20ms ──→ Frame takes 30ms ──→ 33 FPS ──→ Lag!
```

**Future optimization**: Profile with timing to identify slow code.

### Fixed vs Variable Time Step

**Our current approach: Variable time step**

```cpp
update(deltaTime);  // deltaTime varies each frame
```

**Pros**:
- Simple to implement
- Adapts to lag spikes
- Smooth visual motion

**Cons**:
- Physics can be inconsistent with huge deltaTime
- Collision detection can miss fast objects

**Future: Semi-fixed time step** (for robust physics):

```cpp
const float FIXED_DT = 1.0f/60.0f;  // 60 updates per second
float accumulator = 0.0f;

accumulator += deltaTime;
while (accumulator >= FIXED_DT) {
    update(FIXED_DT);  // Always same deltaTime!
    accumulator -= FIXED_DT;
}
render();  // Render happens at variable rate
```

## Phase 4: Render

### Render Pipeline

**Location**: [src/main.cpp:70-77](../src/main.cpp#L70-L77)

```cpp
// Step 1: Clear to background color
window.clear(sf::Color(34, 139, 34));  // Forest green

// Step 2: Draw everything (order matters!)
player.render(window);

// Step 3: Display the frame buffer
window.display();
```

### Double Buffering

SFML uses **double buffering** to prevent screen tearing:

```
┌─────────────────┐        ┌─────────────────┐
│  Front Buffer   │        │  Back Buffer    │
│  (shown to user)│        │  (being drawn)  │
└─────────────────┘        └─────────────────┘

During rendering:
  User sees:    Front Buffer (last frame)
  We draw to:   Back Buffer (current frame)

window.display() swaps them:
  Front ←→ Back

Now:
  User sees:    New frame
  We draw to:   Old frame buffer (cleared)
```

**Why?**
- Prevents flickering
- User never sees half-drawn frame
- Smooth visuals

### Render Order (Z-Order)

Objects drawn **last** appear **on top**:

```cpp
window.clear();          // Background
drawTiles();            // Ground layer
drawShadows();          // Under characters
drawPlayer();           // Player
drawNPCs();             // NPCs
drawParticles();        // Effects
drawUI();               // Always on top
window.display();
```

**Current**: Only drawing player, so no z-ordering needed yet.

### Draw Call Optimization (Future)

Each `window.draw()` is a draw call. Too many = slow!

```cpp
// BAD - 1000 draw calls
for (int i = 0; i < 1000; i++) {
    window.draw(sprite[i]);
}

// GOOD - 1 draw call with vertex array
sf::VertexArray allSprites(sf::Quads, 4000);
// ... set up vertices ...
window.draw(allSprites);  // Single draw call!
```

**When to optimize**: When we have hundreds of tiles/entities.

## Frame Rate Management

### Frame Rate Limiting

**Location**: [src/main.cpp:22](../src/main.cpp#L22)

```cpp
window.setFramerateLimit(60);
```

**What this does**:
- Caps FPS at 60
- Sleeps remaining time each frame
- Prevents wasted CPU/GPU cycles

**Example**:
```
Frame renders in 10ms
Target frame time: 16.67ms (60 FPS)
Sleep for: 6.67ms
```

### VSync vs Frame Limiting

**VSync** (we're NOT using):
```cpp
window.setVerticalSyncEnabled(true);
```
- Syncs with monitor refresh rate
- Can cause input lag
- Refresh rate dependent (might be 144Hz)

**Frame Limiting** (we ARE using):
```cpp
window.setFramerateLimit(60);
```
- Software-based limiting
- Consistent across all monitors
- Lower input lag

**Our choice**: Frame limiting for predictable behavior.

### Measuring FPS

**Add this for debugging**:

```cpp
sf::Clock fpsClock;
int frameCount = 0;

while (window.isOpen()) {
    frameCount++;

    if (fpsClock.getElapsedTime().asSeconds() >= 1.0f) {
        std::cout << "FPS: " << frameCount << std::endl;
        frameCount = 0;
        fpsClock.restart();
    }

    // ... game loop ...
}
```

## Loop Timing Diagram

Visual representation of one frame:

```
Time: 0ms
├─ clock.restart() ──────────→ deltaTime = 0.0167s
│
├─ Event polling (1ms)
│   └─ Process all queued events
│
├─ Update phase (5ms)
│   ├─ handleInput() ────────→ velocity vector
│   └─ update(deltaTime) ────→ new position
│
├─ Render phase (10ms)
│   ├─ window.clear() ───────→ black screen
│   ├─ player.render() ──────→ draw player
│   └─ window.display() ─────→ swap buffers
│
Time: 16ms (sleep 0.67ms to hit 16.67ms)
└─ Next frame begins
```

## Common Issues & Solutions

### Issue 1: Stuttering Movement

**Symptom**: Player moves jerkily

**Causes**:
1. Not using delta time
2. Frame rate not limited
3. VSync fighting with frame limiting

**Solution**:
```cpp
// Make sure you're using deltaTime
position += velocity * speed * deltaTime;  // ✓

// Not this
position += velocity * speed;  // ✗
```

### Issue 2: Input Lag

**Symptom**: Delay between key press and action

**Causes**:
1. Using events for movement (should use polling)
2. VSync enabled
3. Triple buffering

**Solution**:
```cpp
// For movement, use polling not events
if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {  // ✓
    moveUp();
}

// Not events
if (event.key.code == sf::Keyboard::W) {  // ✗ (laggy for movement)
    moveUp();
}
```

### Issue 3: Slow Frame Rate

**Symptom**: FPS drops below 60

**Debug**:
```cpp
auto updateStart = std::chrono::high_resolution_clock::now();
update(deltaTime);
auto updateEnd = std::chrono::high_resolution_clock::now();
auto updateTime = std::chrono::duration_cast<std::chrono::milliseconds>(
    updateEnd - updateStart
).count();

if (updateTime > 10) {
    std::cout << "Update too slow: " << updateTime << "ms\n";
}
```

## Future Enhancements

### State-Based Game Loop

When we add menus/pause:

```cpp
enum class GameState { MENU, PLAYING, PAUSED, DIALOGUE };
GameState currentState = GameState::MENU;

while (window.isOpen()) {
    handleEvents();

    switch (currentState) {
        case GameState::MENU:
            updateMenu(deltaTime);
            renderMenu();
            break;
        case GameState::PLAYING:
            updateGame(deltaTime);
            renderGame();
            break;
        case GameState::PAUSED:
            // Don't update, just render with overlay
            renderGame();
            renderPauseOverlay();
            break;
    }
}
```

### Multithreaded Rendering (Advanced)

For complex games:
```
Thread 1: Update game logic
Thread 2: Render current state
Thread 3: Load assets in background
```

**Our game**: Single-threaded is fine for 2D!

## Performance Benchmarks

**Target Performance**:
- FPS: 60 (16.67ms per frame)
- Update time: < 5ms
- Render time: < 10ms
- Input latency: < 2 frames (33ms)

**Current Performance** (simple scene):
- FPS: Locked at 60
- Update time: < 1ms
- Render time: < 1ms
- Plenty of headroom!

## Summary

The game loop is:
1. **Simple**: Three clear phases
2. **Reliable**: Delta time ensures consistency
3. **Extensible**: Easy to add new systems
4. **Professional**: Follows industry standards

Key takeaways:
- Always use delta time for movement
- Events for discrete actions, polling for continuous
- Render order matters (z-ordering)
- Profile if FPS drops below target

**Last Updated**: 2025-10-24
