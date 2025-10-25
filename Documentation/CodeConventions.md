# Code Conventions & Style Guide

## Overview

This document defines the coding standards for the Adventure Game project. Consistent code style makes the codebase easier to read, maintain, and collaborate on.

## Core Principles

1. **Readability First**: Code is read more than written
2. **Self-Documenting**: Use clear names and structure
3. **Comment the Why, Not the What**: Code shows what, comments explain why
4. **Consistency**: Follow established patterns
5. **Simplicity**: Prefer simple solutions over clever ones

## Naming Conventions

### Classes & Structs

**Format**: `PascalCase` (capitalize first letter of each word)

```cpp
// Good
class Player { };
class TileMap { };
class GameStateManager { };
class NPCDialogueSystem { };

// Bad
class player { };          // lowercase
class tile_map { };        // snake_case
class npcDialogueSystem { }; // camelCase
```

**Naming Guidelines**:
- Use nouns (classes represent things)
- Be specific and descriptive
- Avoid abbreviations unless universally known

```cpp
// Good
class PlayerInventory { };
class AnimationController { };

// Bad
class PlyrInv { };         // Unclear abbreviation
class AC { };              // Too vague
class ThePlayerInventorySystemManager { };  // Too verbose
```

### Functions & Methods

**Format**: `camelCase` (first word lowercase, rest capitalized)

```cpp
// Good
void handleInput();
void updatePosition(float deltaTime);
bool checkCollision(Entity& other);
sf::Vector2f getPosition() const;

// Bad
void HandleInput();        // PascalCase
void update_position();    // snake_case
void UPDATEPOSITION();     // UPPERCASE
```

**Naming Guidelines**:
- Start with verbs (functions do things)
- Getter: `getPropertyName()`
- Setter: `setPropertyName(value)`
- Boolean query: `isCondition()` or `hasProperty()`
- Action: `actionName()`

```cpp
// Good examples
void move(float x, float y);
void loadFromFile(const std::string& filename);
bool isAlive() const;
bool hasItem(ItemType type) const;
int getHealth() const;
void setHealth(int value);

// Bad examples
void pos();                // Unclear
void playerMove();         // Redundant if in Player class
bool alive();              // Should be "isAlive"
```

### Member Variables

**Format**: `m_camelCase` (prefix with `m_`)

```cpp
class Player {
private:
    // Good
    float m_moveSpeed;
    sf::Vector2f m_position;
    sf::Sprite m_sprite;
    std::vector<Item> m_inventory;
    int m_health;

    // Bad
    float moveSpeed;       // No prefix (confuses with local variables)
    float _moveSpeed;      // Wrong prefix
    float mMoveSpeed;      // Wrong style
    float move_speed;      // snake_case
};
```

**Why the `m_` prefix?**
- Immediately identifies member variables
- Prevents naming conflicts with parameters
- Makes `this->` unnecessary

```cpp
// With m_ prefix
void setHealth(int health) {
    m_health = health;  // Clear: member = parameter
}

// Without prefix
void setHealth(int health) {
    health = health;    // Bug! Assigns to itself
    this->health = health;  // Needs 'this->' to clarify
}
```

### Constants

**Format**: `SCREAMING_SNAKE_CASE` or `kPascalCase`

```cpp
// Option 1: SCREAMING_SNAKE_CASE (preferred for #define)
#define MAX_PLAYERS 4
#define TILE_SIZE 32

// Option 2: kPascalCase (preferred for const variables)
const int kMaxPlayers = 4;
const float kTileSize = 32.0f;
const sf::Color kPlayerColor(0, 255, 0);

// Modern C++ (constexpr preferred over const)
constexpr int kMaxPlayers = 4;
constexpr float kGravity = 9.81f;
```

**Project preference**: Use `kPascalCase` for constants

### Enums

**Enum Name**: `PascalCase`
**Enum Values**: `SCREAMING_SNAKE_CASE` or `PascalCase`

```cpp
// C++11 enum class (preferred)
enum class GameState {
    MENU,
    PLAYING,
    PAUSED,
    GAME_OVER
};

// Or PascalCase for enum values
enum class Direction {
    Up,
    Down,
    Left,
    Right
};

// Usage
GameState state = GameState::PLAYING;
Direction facing = Direction::Up;
```

**Why enum class?**
- Type-safe (can't mix different enums)
- Scoped (no name conflicts)
- No implicit conversion to int

### Local Variables & Parameters

**Format**: `camelCase`

```cpp
void updatePlayer(float deltaTime, const sf::RenderWindow& window) {
    // Local variables
    sf::Vector2f velocity(0.0f, 0.0f);
    float speed = 200.0f;
    int frameCount = 0;

    // NOT these
    float DeltaTime;      // PascalCase
    int frame_count;      // snake_case
    sf::Vector2f Velocity;  // PascalCase
}
```

### Files

**Format**: Match class name exactly

```cpp
// Class: Player
// Files: Player.h, Player.cpp

// Class: TileMap
// Files: TileMap.h, TileMap.cpp

// Class: NPCDialogue
// Files: NPCDialogue.h, NPCDialogue.cpp

// Main file (exception)
// File: main.cpp
```

**Directory structure**:
```
include/Player.h         ← Header files
src/Player.cpp          ← Implementation files
```

## Code Formatting

### Indentation

**Standard**: 4 spaces (no tabs)

```cpp
// Good
void update(float deltaTime) {
    if (isAlive()) {
        move(deltaTime);
        checkCollisions();
    }
}

// Bad (inconsistent spacing)
void update(float deltaTime) {
  if (isAlive()) {
      move(deltaTime);
    checkCollisions();
  }
}
```

**Why spaces over tabs?**
- Looks same in all editors
- No tab-width configuration issues
- GitHub/GitLab display correctly

### Braces

**Style**: Opening brace on same line (K&R style)

```cpp
// Good
void function() {
    // code
}

if (condition) {
    // code
} else {
    // code
}

// Also acceptable for short statements
if (isAlive()) return;

// Bad
void function()
{
    // code
}
```

**Exception**: Always use braces for if/while/for, even single lines

```cpp
// Good
if (condition) {
    doSomething();
}

// Bad (easy to add bugs later)
if (condition)
    doSomething();
```

### Line Length

**Maximum**: 100 characters (soft limit), 120 (hard limit)

```cpp
// Good
void setPosition(float x, float y);

// Okay (break at natural points)
void moveEntity(
    float deltaTime,
    const sf::Vector2f& velocity,
    bool checkCollisions
);

// Bad (too long)
void moveEntityWithVelocityAndDeltaTimeWhileCheckingForCollisionsAgainstMapAndOtherEntities(float dt, sf::Vector2f vel);
```

### Whitespace

**Rules**:
- One blank line between function definitions
- Two blank lines between class definitions
- Space after keywords: `if (`, `while (`, `for (`
- Space around operators: `a + b`, not `a+b`
- No space before semicolons

```cpp
// Good
if (x > 0) {
    result = a + b * c;
}

for (int i = 0; i < 10; i++) {
    process(i);
}

// Bad
if(x>0){
    result=a+b*c;
}

for(int i=0;i<10;i++){
    process(i) ;
}
```

## Comments

### Header Comments (File-Level)

```cpp
/*
 * ClassName.cpp - Brief Description
 *
 * Longer description of what this file does.
 * Can span multiple lines.
 */
```

**Example**:

```cpp
/*
 * Player.cpp - Player Character Implementation
 *
 * This file implements all the Player class methods defined in Player.h
 * Handles player movement, rendering, and state management.
 */
```

### Function Comments

**Rule**: Comment **public** methods in header file

```cpp
// Player.h
class Player {
public:
    // Creates a new player at the specified position
    Player(float startX, float startY);

    // Updates player state based on elapsed time
    // deltaTime: Time since last frame in seconds
    void update(float deltaTime);

    // Handles keyboard input for movement
    void handleInput();
};
```

**Implementation**: Only comment complex logic

```cpp
// Player.cpp
void Player::handleInput() {
    // Reset velocity each frame
    m_velocity = sf::Vector2f(0.0f, 0.0f);

    // Check WASD and arrow keys...
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::W)) {
        m_velocity.y = -1.0f;
    }

    // Normalize diagonal movement so player doesn't move faster diagonally
    // Math explanation: If moving diagonally, the velocity vector is longer
    // We need to make it length 1.0 so speed is consistent
    float length = std::sqrt(m_velocity.x * m_velocity.x +
                             m_velocity.y * m_velocity.y);
    if (length != 0.0f) {
        m_velocity.x /= length;
        m_velocity.y /= length;
    }
}
```

### Inline Comments

**Good inline comments** (explain WHY):

```cpp
// Use negative Y because screen coordinates have origin at top-left
m_velocity.y = -1.0f;

// Subtract half the player size to center the position
player.setPosition(400.0f - 16.0f, 300.0f - 16.0f);

// Check for zero to avoid divide-by-zero crash
if (length != 0.0f) {
    m_velocity /= length;
}
```

**Bad inline comments** (explain WHAT - obvious from code):

```cpp
// Set velocity Y to -1
m_velocity.y = -1.0f;  // BAD: Obvious from code

// Increment i
i++;  // BAD: Pointless

// Call render
player.render(window);  // BAD: Stating the obvious
```

### TODO Comments

```cpp
// TODO: Add sprite animation when we have graphics
// FIXME: This causes lag with 1000+ entities, needs optimization
// HACK: Temporary workaround until collision system is implemented
// NOTE: This must match the tile size in TileMap
```

**Format**: `// TODO(name): Description`

```cpp
// TODO(yourname): Implement diagonal wall collision
// FIXME(yourname): Memory leak when loading large maps
```

## C++ Best Practices

### Modern C++ (C++17)

**Use**:
- `auto` for obvious types
- Range-based for loops
- `nullptr` instead of `NULL`
- `constexpr` for compile-time constants
- Smart pointers (`std::unique_ptr`, `std::shared_ptr`)

```cpp
// Good (modern C++)
auto players = std::vector<std::unique_ptr<Player>>();
for (const auto& player : players) {
    player->update(deltaTime);
}

if (ptr == nullptr) {
    ptr = std::make_unique<Player>(0, 0);
}

constexpr int kTileSize = 32;

// Bad (old C++ style)
std::vector<Player*> players;
for (int i = 0; i < players.size(); i++) {
    players[i]->update(deltaTime);
}

if (ptr == NULL) {  // Use nullptr
    ptr = new Player(0, 0);  // Use smart pointers
}

#define TILE_SIZE 32  // Use constexpr
```

### Const Correctness

**Rules**:
- Mark methods `const` if they don't modify state
- Pass large objects by `const&`
- Use `const` for values that shouldn't change

```cpp
class Player {
public:
    // Const method - doesn't modify player
    sf::Vector2f getPosition() const;

    // Non-const - modifies player
    void setPosition(float x, float y);

    // Pass by const reference (avoids copy)
    void render(const sf::RenderWindow& window);
};

// Const parameters
void processName(const std::string& name) {
    // name cannot be modified
}
```

### Initialization

**Prefer**: Member initializer lists

```cpp
// Good
Player::Player(float x, float y)
    : m_moveSpeed(200.0f),
      m_velocity(0.0f, 0.0f),
      m_position(x, y)
{
    // Constructor body
}

// Less efficient (assignment after default construction)
Player::Player(float x, float y) {
    m_moveSpeed = 200.0f;
    m_velocity = sf::Vector2f(0.0f, 0.0f);
    m_position = sf::Vector2f(x, y);
}
```

### Error Handling

**Current**: Simple checks and assertions

```cpp
// Runtime check
if (length != 0.0f) {
    m_velocity /= length;
}

// Debug-only assertion
#include <cassert>
assert(m_health >= 0 && "Health cannot be negative!");

// File loading
if (!texture.loadFromFile("player.png")) {
    std::cerr << "Error: Could not load player.png" << std::endl;
    return false;
}
```

**Future**: Exception handling for critical errors

```cpp
try {
    map.loadFromFile("level1.json");
} catch (const std::exception& e) {
    std::cerr << "Failed to load map: " << e.what() << std::endl;
    // Fallback or exit
}
```

## SFML-Specific Guidelines

### Pass by Reference

```cpp
// Good - pass window by reference
void render(sf::RenderWindow& window);

// Bad - copying window is expensive and wrong
void render(sf::RenderWindow window);
```

### Resource Loading

**Load once, use many times**:

```cpp
// Good
class ResourceManager {
    std::map<std::string, sf::Texture> m_textures;

public:
    sf::Texture& getTexture(const std::string& name) {
        if (m_textures.find(name) == m_textures.end()) {
            m_textures[name].loadFromFile(name);
        }
        return m_textures[name];
    }
};

// Use:
sprite1.setTexture(resources.getTexture("player.png"));
sprite2.setTexture(resources.getTexture("player.png"));  // Same texture!
```

### Delta Time

**Always use delta time for movement/timers**:

```cpp
// Good
position += velocity * speed * deltaTime;

// Bad - frame rate dependent
position += velocity * speed;
```

## Header Files

### Include Guards

**Use**: `#ifndef` / `#define` / `#endif`

```cpp
// Player.h
#ifndef PLAYER_H
#define PLAYER_H

// Class definition...

#endif // PLAYER_H
```

**Alternative** (C++11): `#pragma once`

```cpp
// Player.h
#pragma once

// Class definition...
```

**Project standard**: Use `#ifndef` for compatibility

### Include Order

```cpp
// 1. Related header (for .cpp files)
#include "Player.h"

// 2. C++ standard library
#include <iostream>
#include <vector>
#include <cmath>

// 3. Third-party libraries
#include <SFML/Graphics.hpp>

// 4. Project headers
#include "TileMap.h"
#include "NPC.h"
```

### Forward Declarations

**Use when possible** (reduces compile times):

```cpp
// Player.h

// Forward declarations (no need to include)
class TileMap;
class NPC;
namespace sf {
    class RenderWindow;
}

class Player {
    void checkCollision(const TileMap& map);
    void interact(NPC& npc);
};

// Then in Player.cpp, include the full headers
#include "TileMap.h"
#include "NPC.h"
```

## Git Commit Messages

### Format

```
<type>: <short summary> (max 50 chars)

<optional body - explain what and why, not how>

<optional footer - references, breaking changes>
```

### Types

- `feat`: New feature
- `fix`: Bug fix
- `docs`: Documentation only
- `style`: Code style (formatting, no logic change)
- `refactor`: Code restructuring (no feature change)
- `perf`: Performance improvement
- `test`: Adding tests
- `chore`: Maintenance (build, dependencies)

### Examples

```
feat: Add player movement with WASD keys

Implements basic 4-directional movement with velocity normalization
for consistent diagonal speed. Movement is frame-rate independent
using delta time.

fix: Prevent divide by zero in velocity normalization

Added check for zero-length velocity vector before normalizing.
Without this, pressing opposite keys (W+S) would crash the game.

docs: Add comprehensive architecture documentation

Created Documentation/ folder with detailed explanations of:
- Overall system architecture
- Game loop implementation
- Player movement system
```

## File Organization

### Source File Template

```cpp
/*
 * ClassName.cpp - Brief Description
 *
 * Detailed explanation of purpose.
 */

// Includes
#include "ClassName.h"
#include <iostream>

// Anonymous namespace for file-local helpers
namespace {
    // Helper functions only used in this file
    float calculateDistance(float x1, float y1, float x2, float y2) {
        return std::sqrt((x2-x1)*(x2-x1) + (y2-y1)*(y2-y1));
    }
}

// Class implementation
ClassName::ClassName()
    : m_memberVariable(0)
{
    // Constructor
}

void ClassName::publicMethod() {
    // Implementation
}
```

### Header File Template

```cpp
/*
 * ClassName.h - Brief Description
 *
 * Detailed explanation of purpose.
 */

#ifndef CLASSNAME_H
#define CLASSNAME_H

// Includes (minimal - use forward declarations)
#include <SFML/Graphics.hpp>

// Forward declarations
class OtherClass;

class ClassName {
public:
    // Public methods
    ClassName();
    void publicMethod();

    // Getters/Setters
    int getValue() const;
    void setValue(int value);

private:
    // Private members
    int m_memberVariable;

    // Private methods
    void privateHelper();
};

#endif // CLASSNAME_H
```

## Code Review Checklist

Before committing code:

- [ ] Follows naming conventions (PascalCase, camelCase, m_ prefix)
- [ ] Properly indented (4 spaces)
- [ ] Comments explain WHY, not WHAT
- [ ] No magic numbers (use named constants)
- [ ] Const correctness (const methods, const&)
- [ ] No memory leaks (use smart pointers)
- [ ] Delta time used for movement/timing
- [ ] Include guards in all headers
- [ ] No compiler warnings
- [ ] Code tested and working

## Tools & Automation

### Recommended Editor Settings (VSCode)

```json
{
    "editor.tabSize": 4,
    "editor.insertSpaces": true,
    "editor.rulers": [100, 120],
    "files.trimTrailingWhitespace": true,
    "files.insertFinalNewline": true
}
```

### ClangFormat (Optional)

`.clang-format` configuration:

```yaml
BasedOnStyle: Google
IndentWidth: 4
ColumnLimit: 100
PointerAlignment: Left
```

Usage:
```bash
clang-format -i src/*.cpp include/*.h
```

## Common Mistakes to Avoid

### 1. Magic Numbers

```cpp
// Bad
m_shape.setSize(sf::Vector2f(32.0f, 32.0f));
if (m_health < 100) { }

// Good
constexpr float kTileSize = 32.0f;
constexpr int kMaxHealth = 100;

m_shape.setSize(sf::Vector2f(kTileSize, kTileSize));
if (m_health < kMaxHealth) { }
```

### 2. Not Using Delta Time

```cpp
// Bad - frame rate dependent!
position += velocity;

// Good - frame rate independent
position += velocity * deltaTime;
```

### 3. Inconsistent Naming

```cpp
// Bad - mixing styles
float playerSpeed;
float m_moveVelocity;
float MaxHealth;

// Good - consistent
float m_playerSpeed;
float m_moveVelocity;
float m_maxHealth;
```

### 4. Memory Leaks

```cpp
// Bad
Player* player = new Player(0, 0);
// ... (forgot to delete)

// Good
auto player = std::make_unique<Player>(0, 0);
// Automatically deleted
```

## Summary

**Key Points**:
- PascalCase for classes, camelCase for functions, m_camelCase for members
- 4 spaces indentation, braces on same line
- Comment WHY not WHAT
- Use modern C++ (auto, smart pointers, constexpr)
- Always use delta time
- Pass large objects by const&

When in doubt, look at existing code and follow the pattern!

**Last Updated**: 2025-10-24
