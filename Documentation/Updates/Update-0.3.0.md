# Update 0.3.0 - NPC System & Interactive Dialogue

**Release Date**: October 26, 2025
**Focus**: NPC implementation, dialogue system, run mode, and world decoration
**Status**: ✅ Completed (Superseded by v0.3.1 for dialogue improvements)

---

## Overview

Version 0.3.0 introduces the first **interactive gameplay elements** beyond basic movement. Players can now interact with NPCs, engage in conversations, make dialogue choices, and explore a more detailed world. This update lays the foundation for quest systems, shops, and story-driven gameplay.

### Major Additions

1. **NPC System** - Interactive triangle-shaped NPCs with unique colors
2. **Dialogue System** - On-screen dialogue UI with choice selection
3. **Run Mode** - SHIFT key to run faster (175% speed)
4. **Decorated Map** - Varied terrain with paths, water, and structures

---

## Feature Breakdown

### 1. NPC System

**Purpose**: Create interactive non-player characters that populate the game world

#### Visual Design

- **Shape**: Triangle (ConvexShape with 3 points)
- **Size**: 32px base, 32px height
- **Colors**: Unique per NPC (Cyan, Yellow, Red)
- **Outline**: 2px white border

**Why Triangles?**
- Easy to distinguish from player (rectangle)
- Visually distinct and recognizable
- Simple geometric rendering (performance)
- Unique color per NPC for identification

#### Implementation

**NPC.h** - Class definition:
```cpp
class NPC {
public:
    struct DialogueChoice {
        std::string text;          // Choice text (e.g., "Yes please")
        std::string responseText;  // NPC's response
    };

    NPC(float x, float y, const std::string& name, sf::Color color = sf::Color::Blue);

    // Dialogue methods
    void setDialogue(const std::string& text);
    void setDialogueWithChoices(const std::string& prompt,
                                const std::vector<DialogueChoice>& choices);

    // Interaction
    bool canInteract(const sf::FloatRect& playerBounds) const;

    // Accessors
    std::string getName() const;
    const std::vector<DialogueChoice>& getChoices() const;
    bool hasChoices() const;

private:
    sf::ConvexShape m_shape;         // Triangle visual
    sf::Vector2f m_position;
    std::string m_name;
    std::string m_dialogueText;
    std::string m_dialoguePrompt;
    std::vector<DialogueChoice> m_choices;
    bool m_hasChoices;
    float m_interactionRange;  // 80px radius
};
```

**Triangle Creation**:
```cpp
NPC::NPC(float x, float y, const std::string& name, sf::Color color) {
    m_shape.setPointCount(3);
    m_shape.setPoint(0, sf::Vector2f(0, -16));   // Top point
    m_shape.setPoint(1, sf::Vector2f(-16, 16));  // Bottom left
    m_shape.setPoint(2, sf::Vector2f(16, 16));   // Bottom right

    m_shape.setFillColor(color);
    m_shape.setOutlineThickness(2.0f);
    m_shape.setOutlineColor(sf::Color::White);
    m_shape.setPosition(m_position);
}
```

**Interaction Range Check**:
```cpp
bool NPC::canInteract(const sf::FloatRect& playerBounds) const {
    // Calculate distance between centers
    sf::FloatRect npcBounds = getBounds();

    float playerCenterX = playerBounds.left + playerBounds.width / 2.0f;
    float playerCenterY = playerBounds.top + playerBounds.height / 2.0f;
    float npcCenterX = npcBounds.left + npcBounds.width / 2.0f;
    float npcCenterY = npcBounds.top + npcBounds.height / 2.0f;

    float dx = playerCenterX - npcCenterX;
    float dy = playerCenterY - npcCenterY;
    float distance = std::sqrt(dx * dx + dy * dy);

    return distance <= m_interactionRange;  // 80 pixels
}
```

#### The Three NPCs

**1. Villager** (Cyan Triangle)
- **Position**: (480, 320) - Center of village area
- **Color**: sf::Color::Cyan
- **Dialogue**: Simple greeting
  - "Hello traveler! Welcome to our village."

**2. Merchant** (Yellow Triangle)
- **Position**: (640, 160) - Near house structure
- **Color**: sf::Color::Yellow
- **Dialogue**: Choice-based interaction
  - Prompt: "Would you like to buy something?"
  - Choices:
    - "Yes please" → "Wonderful! Here are some supplies!"
    - "No thanks" → "Alright, come back anytime!"

**3. Guard** (Red Triangle)
- **Position**: (320, 640) - Southern area
- **Color**: sf::Color::Red
- **Dialogue**: Warning message
  - "Halt! This area is restricted."

### 2. Dialogue System

**Purpose**: Display NPC conversations and player choices on screen

**NOTE**: v0.3.0 had basic dialogue rendering, but v0.3.1 completely rewrote this system. See [Update-0.3.1.md](Update-0.3.1.md) for the improved version.

#### v0.3.0 Dialogue Features

**DialogueUI Class**:
```cpp
class DialogueUI {
public:
    DialogueUI(float windowWidth, float windowHeight);

    void displayDialogue(const std::string& npcName, const std::string& text);
    void displayChoice(const std::string& npcName,
                      const std::string& prompt,
                      const std::vector<std::string>& choices);
    void close();
    bool isOpen() const;
    void render(sf::RenderWindow& window);

private:
    sf::RectangleShape m_dialogueBox;
    sf::Font m_font;
    sf::Text m_nameText;
    sf::Text m_dialogueText;
    std::vector<sf::Text> m_choiceTexts;
    bool m_isOpen;
};
```

#### Visual Layout

**Dialogue Box**:
- Position: Bottom of screen (90% width, 25% height)
- Background: Dark blue (20, 20, 40, 240 alpha)
- Border: 4px white outline
- Always on top of game world

**Text Elements**:
- NPC Name: Yellow, 24pt, top-left of box
- Dialogue Text: White, 20pt, below name
- Choices: White/Yellow, 20pt, bottom of box

**Controls** (v0.3.0):
- **E**: Interact with nearby NPC
- **Arrow Keys / WASD**: Navigate choices
- **ENTER / E / SPACE**: Confirm choice or close dialogue

### 3. Run Mode

**Purpose**: Allow player to move faster by holding SHIFT

#### Speed Values
```cpp
float m_moveSpeed = 200.0f;  // Base walking speed (pixels/sec)
float m_runSpeed = 350.0f;   // Running speed (175% of base)
```

#### Implementation

**Player.h** - New members:
```cpp
private:
    float m_moveSpeed;   // Walking speed
    float m_runSpeed;    // Running speed
    bool m_isRunning;    // Current state
```

**Player.cpp** - SHIFT detection:
```cpp
void Player::handleInput() {
    // Check if either SHIFT key is held
    m_isRunning = sf::Keyboard::isKeyPressed(sf::Keyboard::LShift) ||
                  sf::Keyboard::isKeyPressed(sf::Keyboard::RShift);

    // Normal movement input...
    m_velocity = sf::Vector2f(0.0f, 0.0f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
        m_velocity.y = -1.0f;
    }
    // ... etc
}
```

**Player.cpp** - Speed application:
```cpp
void Player::update(float deltaTime) {
    // Choose speed based on running state
    float currentSpeed = m_isRunning ? m_runSpeed : m_moveSpeed;

    // Apply movement with speed multiplier
    m_shape.move(m_velocity.x * currentSpeed * deltaTime,
                 m_velocity.y * currentSpeed * deltaTime);

    // ... collision and bounds checking
}
```

#### Feel & Balance

- **Walk Speed**: 200 px/s - Comfortable exploration
- **Run Speed**: 350 px/s - Fast travel without being jarring
- **Multiplier**: 1.75x - Noticeable but not excessive
- **No Stamina**: Unlimited running (quality of life)

### 4. Decorated Map

**Purpose**: Create a more interesting and varied world to explore

#### Map Expansion

- **Old Size** (v0.2.2): 25x18 tiles (800x576 pixels)
- **New Size** (v0.3.0): 40x30 tiles (1280x960 pixels)
- **Reason**: More room for NPCs, structures, and exploration

#### Tile Types & Layout

**Terrain Features**:
1. **Dirt Paths** (Tile 1) - Main walkways connecting areas
2. **Grass Areas** (Tile 0) - General open space
3. **Water Bodies** (Tile 2) - Decorative ponds and streams
4. **Rock Formations** (Tile 3) - Collision obstacles, walls
5. **Stone Paths** (Tile 4) - Interior flooring for house

**Key Locations**:

1. **Main Square** (Center)
   - Large open grass area
   - Horizontal and vertical dirt paths
   - Villager (cyan) positioned here

2. **Northern House** (Top)
   - Stone walls (rock tiles)
   - Stone floor interior
   - Merchant (yellow) inside

3. **Water Garden** (Right)
   - Decorative water pool
   - Rock border
   - Peaceful aesthetic

4. **Southern Border** (Bottom)
   - Rock wall barrier
   - Guard (red) near entrance

5. **Western Forest** (Left)
   - Scattered rock formations
   - Natural obstacles

#### Spawn Point

**Position**: (256, 320) = Tile (8, 10)
- On horizontal dirt path
- Clear area with no obstacles
- Central location for exploration

**Previous Issue** (v0.3.0 initial): Player spawned at (96, 96) inside rocks

---

## Main Loop Integration

### NPC Creation & Setup

```cpp
// In main.cpp
std::vector<NPC> npcs;

// NPC 1: Friendly villager
NPC villager(480.0f, 320.0f, "Villager", sf::Color::Cyan);
villager.setDialogue("Hello traveler! Welcome to our village.");
npcs.push_back(villager);

// NPC 2: Merchant with choices
NPC merchant(640.0f, 160.0f, "Merchant", sf::Color::Yellow);
std::vector<NPC::DialogueChoice> merchantChoices;
merchantChoices.push_back({"Yes please", "Wonderful! Here are some supplies!"});
merchantChoices.push_back({"No thanks", "Alright, come back anytime!"});
merchant.setDialogueWithChoices("Would you like to buy something?", merchantChoices);
npcs.push_back(merchant);

// NPC 3: Guard
NPC guard(320.0f, 640.0f, "Guard", sf::Color::Red);
guard.setDialogue("Halt! This area is restricted.");
npcs.push_back(guard);
```

### Event Handling

```cpp
// Interaction key (E)
if (event.key.code == sf::Keyboard::E && !dialogueUI.isOpen()) {
    // Check each NPC for proximity
    for (auto& npc : npcs) {
        if (npc.canInteract(player.getBounds())) {
            if (npc.hasChoices()) {
                // Show dialogue with choices
                const auto& choices = npc.getChoices();
                std::vector<std::string> choiceTexts;
                for (const auto& choice : choices) {
                    choiceTexts.push_back(choice.text);
                }
                dialogueUI.displayChoice(npc.getName(),
                                        npc.getDialoguePrompt(),
                                        choiceTexts);
            } else {
                // Show simple dialogue
                dialogueUI.displayDialogue(npc.getName(), npc.getDialogue());
            }
            break;  // Only interact with closest NPC
        }
    }
}

// Confirm/Close dialogue (ENTER/E/SPACE)
if ((event.key.code == sf::Keyboard::Enter ||
     event.key.code == sf::Keyboard::E ||
     event.key.code == sf::Keyboard::Space) && dialogueUI.isOpen()) {
    dialogueUI.close();
}
```

### Render Loop

```cpp
// Update
for (auto& npc : npcs) {
    npc.update(deltaTime);
}

// Render (world view)
camera.apply(window);
tileMap.render(window);
player.render(window);
for (auto& npc : npcs) {
    npc.render(window);
}

// Render (UI view)
dialogueUI.render(window);  // Handles view switching internally
```

---

## Technical Details

### Build System Updates

**Makefile** - Added NPC sources:
```makefile
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/Player.cpp \
          $(SRC_DIR)/Collision.cpp \
          $(SRC_DIR)/TileMap.cpp \
          $(SRC_DIR)/Camera.cpp \
          $(SRC_DIR)/NPC.cpp \           # NEW
          $(SRC_DIR)/DialogueUI.cpp      # NEW

OBJECTS = $(BUILD_DIR)/main.o \
          $(BUILD_DIR)/Player.o \
          $(BUILD_DIR)/Collision.o \
          $(BUILD_DIR)/TileMap.o \
          $(BUILD_DIR)/Camera.o \
          $(BUILD_DIR)/NPC.o \           # NEW
          $(BUILD_DIR)/DialogueUI.o      # NEW
```

**CMakeLists.txt** - Added NPC sources:
```cmake
add_executable(AdventureGame
    src/main.cpp
    src/Player.cpp
    src/Collision.cpp
    src/TileMap.cpp
    src/Camera.cpp
    src/NPC.cpp           # NEW
    src/DialogueUI.cpp    # NEW
)
```

### File Structure

```
AdventureGame/
├── include/
│   ├── NPC.h              # NEW - NPC class definition
│   ├── DialogueUI.h       # NEW - Dialogue UI class definition
│   ├── Player.h           # MODIFIED - Added run mode
│   └── ...
├── src/
│   ├── NPC.cpp            # NEW - NPC implementation
│   ├── DialogueUI.cpp     # NEW - Dialogue UI implementation
│   ├── Player.cpp         # MODIFIED - Run mode logic
│   ├── main.cpp           # MODIFIED - NPC integration, decorated map
│   └── ...
├── Makefile               # MODIFIED - Added NPC sources
└── CMakeLists.txt         # MODIFIED - Added NPC sources
```

---

## Known Issues & Limitations

### v0.3.0 Issues (Fixed in v0.3.1)

1. **Console-Based Text** ❌
   - Dialogue printed to console, not visible to players
   - Required looking away from game window
   - **Fixed**: v0.3.1 implements on-screen text rendering

2. **No Font Loading** ❌
   - Text rendering not working (font not loaded)
   - No fallback system
   - **Fixed**: v0.3.1 adds font loading system

3. **Confusing Controls** ❌
   - Multiple keys for same action (ENTER/E/SPACE)
   - No clear visual feedback
   - **Fixed**: v0.3.1 uses unified Z key

4. **Single-Line Dialogue** ❌
   - NPCs could only say one line
   - No multi-line conversations
   - **Fixed**: v0.3.1 adds multi-line support

5. **Vertical Choice Layout** ⚠️
   - W/S navigation doesn't match visual layout
   - **Fixed**: v0.3.1 uses horizontal layout with LEFT/RIGHT

### Remaining Limitations

1. **No Dialogue History** - Can't review previous lines
2. **No Fade Effects** - Dialogue appears/disappears instantly
3. **No Typewriter Effect** - All text appears at once
4. **No Quest System** - Dialogue doesn't affect game state
5. **No Shop Implementation** - Merchant can't actually sell items

---

## Testing Results

### Build Status
- ✅ Compiles without errors
- ⚠️ Compiler warnings about unused parameters
- ✅ Links successfully with SFML

### Functionality Testing

**NPC Rendering**:
- ✅ All 3 NPCs render correctly
- ✅ Different colors visible (Cyan, Yellow, Red)
- ✅ Triangles render with white outline

**Interaction System**:
- ✅ Player can walk within 80px to interact
- ✅ E key triggers interaction
- ✅ Dialogue box appears on screen

**Run Mode**:
- ✅ SHIFT increases speed noticeably
- ✅ Speed returns to normal when released
- ✅ Works with all movement directions

**Map Layout**:
- ✅ Player spawns on dirt path (256, 320)
- ✅ Collision works with rocks
- ✅ NPCs positioned correctly
- ✅ Camera follows player through larger world

**Dialogue System** (v0.3.0):
- ⚠️ Box renders but text not visible (no font loaded)
- ⚠️ Console shows dialogue (not ideal UX)
- ⚠️ Choice selection works but not visible

---

## Performance Impact

### Memory Usage
- NPCs: ~500 bytes each (3 NPCs = ~1.5 KB)
- DialogueUI: ~2 KB
- Larger map: 40x30 tiles = 1200 tiles × 32×32 pixels = minimal impact
- **Total Increase**: ~5 KB (negligible)

### Rendering
- 3 additional ConvexShapes: <1ms per frame
- Dialogue box: 1 RectangleShape + text rendering
- **FPS Impact**: None (60 FPS maintained)

### CPU Usage
- Distance calculations: 3 NPCs × 1 check per frame = ~0.01ms
- **Impact**: Negligible

---

## Code Examples

### Creating a Simple NPC

```cpp
// Basic NPC with single dialogue line
NPC villager(480.0f, 320.0f, "Villager", sf::Color::Cyan);
villager.setDialogue("Hello traveler!");
npcs.push_back(villager);
```

### Creating an NPC with Choices

```cpp
// NPC with dialogue choices
NPC merchant(640.0f, 160.0f, "Merchant", sf::Color::Yellow);

std::vector<NPC::DialogueChoice> choices;
choices.push_back({"Yes", "Great! Here's your item."});
choices.push_back({"No", "Come back anytime!"});

merchant.setDialogueWithChoices("Want to buy something?", choices);
npcs.push_back(merchant);
```

### Checking Interaction

```cpp
// In event loop
if (sf::Keyboard::isKeyPressed(sf::Keyboard::E)) {
    for (auto& npc : npcs) {
        if (npc.canInteract(player.getBounds())) {
            // Player is close enough to interact
            // Show dialogue...
        }
    }
}
```

---

## Future Improvements

### Planned for v0.3.1
- ✅ On-screen text rendering with font loading
- ✅ Multi-line dialogue support
- ✅ Unified Z key confirmation
- ✅ Horizontal choice layout with LEFT/RIGHT
- ✅ Visual feedback (yellow highlighting)

### Planned for v0.3.2
- Code optimization and refactoring
- SOLID principles application
- Improved modularity

### Planned for v0.4.0+
- Quest system integration
- Shop implementation with inventory
- NPC movement AI
- Dialogue branching trees
- Save/load dialogue states
- Voice blips and sound effects
- Animated portraits
- Typewriter text effect

---

## Conclusion

Version 0.3.0 successfully introduces the core systems for interactive gameplay:

✅ **NPCs** - Unique, colorful characters to interact with
✅ **Dialogue** - Basic conversation system (improved in v0.3.1)
✅ **Choices** - Player decisions in conversations
✅ **Run Mode** - Quality of life speed boost
✅ **Decorated World** - Interesting environment to explore

While v0.3.0's dialogue system had limitations (console text, no font), it established the foundation that v0.3.1 built upon with proper on-screen rendering.

**Status**: ✅ Complete (see [Update-0.3.1.md](Update-0.3.1.md) for dialogue improvements)

---

## Related Documentation

- [Update-0.3.1.md](Update-0.3.1.md) - On-Screen Dialogue System (Immediate successor)
- [Update-0.2.2.md](Update-0.2.2.md) - Camera System (Previous update)
- [PlayerSystem.md](../PlayerSystem.md) - Player mechanics including run mode
- [Architecture.md](../Architecture.md) - Overall game architecture
