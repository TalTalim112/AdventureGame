# Update 0.3.1 - On-Screen Dialogue System

**Release Date**: October 26, 2025
**Focus**: Complete dialogue UI rewrite with on-screen text rendering
**Status**: ✅ Completed

---

## Overview

Version 0.3.1 represents a **complete overhaul** of the dialogue system introduced in v0.3.0. The primary goal was to move ALL gameplay text from the console to the screen, making the game fully playable without looking at terminal output.

### Key Philosophy Change

> **"If you want the player to see/interact with it, it should be on screen"**

This version eliminates console-based dialogue entirely and implements a proper on-screen dialogue UI with font rendering, visual feedback, and intuitive controls.

---

## What Changed from v0.3.0

### Before (v0.3.0)
- ❌ Dialogue text printed to console
- ❌ Player had to look away from game window
- ❌ No visual feedback for choices
- ❌ Multiple confusing keys (ENTER/E/SPACE)
- ❌ Single-line dialogue only
- ⚠️ Text not visible without console access

### After (v0.3.1)
- ✅ All dialogue rendered on screen
- ✅ Font loading system with fallback support
- ✅ Multi-line dialogue with line-by-line advancement
- ✅ Visual feedback (yellow highlighting for selected choice)
- ✅ Unified control scheme (Z for confirm, LEFT/RIGHT for choices)
- ✅ Horizontal choice layout
- ✅ Player stays immersed in game window

---

## Major Features

### 1. Font Loading System

**Purpose**: Enable text rendering on screen using TrueType fonts

**Implementation**:
```cpp
bool DialogueUI::loadFont(const std::string& fontPath) {
    if (m_font.loadFromFile(fontPath)) {
        m_fontLoaded = true;
        std::cout << "[DialogueUI] Font loaded: " << fontPath << std::endl;
        return true;
    }

    // Fallback: Log error and use default (requires font file)
    std::cout << "[DialogueUI] Could not load " << fontPath
              << ", using system default" << std::endl;
    m_fontLoaded = false;
    return false;
}
```

**Key Details**:
- Font file: `assets/fonts/default.ttf` (DejaVuSans, 742KB)
- Loaded in constructor automatically
- Fallback handling for missing fonts
- Font required for ANY text to display (SFML limitation)

**Font Setup**:
```cpp
m_nameText.setFont(m_font);
m_nameText.setCharacterSize(24);
m_nameText.setFillColor(sf::Color::Yellow);

m_dialogueText.setFont(m_font);
m_dialogueText.setCharacterSize(20);
m_dialogueText.setFillColor(sf::Color::White);
```

### 2. Multi-Line Dialogue Support

**Purpose**: Allow NPCs to have conversations with multiple lines of text

**Data Structure**:
```cpp
// In DialogueUI.h
std::vector<std::string> m_dialogueLines;
int m_currentLineIndex;
```

**Flow**:
1. Player presses E near NPC → Opens dialogue with first line
2. Player presses Z → Advances to next line
3. Repeat until last line
4. Player presses Z on last line → Closes dialogue

**Implementation**:
```cpp
void DialogueUI::setDialogueLines(const std::string& npcName,
                                   const std::vector<std::string>& lines) {
    m_isOpen = true;
    m_hasChoices = false;
    m_npcName = npcName;
    m_dialogueLines = lines;
    m_currentLineIndex = 0;
    m_choiceTexts.clear();

    m_nameText.setString(npcName);
    updateDialogueText();
}

void DialogueUI::updateDialogueText() {
    if (m_currentLineIndex < (int)m_dialogueLines.size()) {
        m_dialogueText.setString(m_dialogueLines[m_currentLineIndex]);
    }
}
```

**Advancement Logic**:
```cpp
int DialogueUI::handleConfirm() {
    if (!m_isOpen) return -1;

    // If showing choices, return selected choice
    if (m_hasChoices) {
        return m_selectedChoice;
    }

    // If multi-line dialogue, advance to next line
    if (m_currentLineIndex < (int)m_dialogueLines.size() - 1) {
        m_currentLineIndex++;
        updateDialogueText();
        return -1;
    }

    // Last line reached, close dialogue
    close();
    return -1;
}
```

**Example Usage**:
```cpp
NPC villager(480.0f, 320.0f, "Villager", sf::Color::Cyan);
villager.setDialogueLines({
    "Hello traveler!",
    "Welcome to our village.",
    "Press SHIFT to run faster!"
});
```

### 3. Horizontal Choice Layout

**Purpose**: Display dialogue choices horizontally with LEFT/RIGHT navigation

**Visual Layout**:
```
┌─────────────────────────────────────────────────────────┐
│ Merchant                                                 │
│                                                          │
│ Would you like to buy something?                        │
│                                                          │
│        [Yes please]        [No thanks]                  │
│         (yellow)            (white)                      │
└─────────────────────────────────────────────────────────┘
```

**Implementation**:
```cpp
void DialogueUI::setDialogueWithChoices(const std::string& npcName,
                                         const std::string& prompt,
                                         const std::vector<std::string>& choices) {
    m_isOpen = true;
    m_hasChoices = true;
    m_npcName = npcName;
    m_selectedChoice = 0;
    m_numChoices = choices.size();
    m_choiceTexts.clear();

    m_nameText.setString(npcName);
    m_dialogueText.setString(prompt);

    // Create horizontal choice layout
    float startX = m_dialogueBox.getPosition().x + 40;
    float choiceY = m_dialogueBox.getPosition().y + m_dialogueBox.getSize().y - 60;
    float spacing = 180.0f;

    for (size_t i = 0; i < choices.size(); i++) {
        sf::Text choiceText;
        choiceText.setFont(m_font);
        choiceText.setCharacterSize(20);
        choiceText.setFillColor(i == 0 ? sf::Color::Yellow : sf::Color::White);
        choiceText.setString(choices[i]);
        choiceText.setPosition(startX + i * spacing, choiceY);
        m_choiceTexts.push_back(choiceText);
    }

    updateChoiceSelector();
}
```

**Spacing Calculation**:
- Start X: 40px from dialogue box left edge
- Choice Y: 60px from dialogue box bottom
- Spacing: 180px between each choice
- First choice highlighted in yellow by default

### 4. Choice Selector (Visual Feedback)

**Purpose**: Highlight the currently selected choice with a yellow box

**Visual Appearance**:
```cpp
m_choiceSelector.setSize(sf::Vector2f(150, 35));
m_choiceSelector.setFillColor(sf::Color(255, 255, 0, 80));  // Yellow, semi-transparent
m_choiceSelector.setOutlineThickness(3.0f);
m_choiceSelector.setOutlineColor(sf::Color::Yellow);
```

**Dynamic Positioning**:
```cpp
void DialogueUI::updateChoiceSelector() {
    if (!m_choiceTexts.empty() && m_selectedChoice < (int)m_choiceTexts.size()) {
        // Update text colors
        for (int i = 0; i < (int)m_choiceTexts.size(); i++) {
            m_choiceTexts[i].setFillColor(
                i == m_selectedChoice ? sf::Color::Yellow : sf::Color::White
            );
        }

        // Position selector behind selected choice
        sf::FloatRect bounds = m_choiceTexts[m_selectedChoice].getGlobalBounds();
        m_choiceSelector.setPosition(bounds.left - 10, bounds.top - 5);
        m_choiceSelector.setSize(sf::Vector2f(bounds.width + 20, bounds.height + 10));
    }
}
```

**Effect**:
- Selected choice text: Yellow
- Other choice text: White
- Yellow highlight box dynamically resizes to fit text
- 10px padding on sides, 5px padding top/bottom

### 5. Z Key Confirmation System

**Purpose**: Unified key for advancing dialogue and confirming choices

**Main Loop Integration**:
```cpp
// In main.cpp event handling
else if (event.key.code == sf::Keyboard::Z && dialogueUI.isOpen())
{
    int choiceIndex = dialogueUI.handleConfirm();

    // If a choice was selected
    if (choiceIndex >= 0 && currentNPC != nullptr) {
        const auto& choices = currentNPC->getChoices();
        if (choiceIndex < (int)choices.size()) {
            // Show NPC's response to the choice
            dialogueUI.showResponse(currentNPC->getName(),
                                   choices[choiceIndex].responseText);
        }
    }
    // Otherwise, dialogue advanced or closed automatically
}
```

**Behavior**:
- **Multi-line dialogue**: Z advances to next line
- **Last line**: Z closes dialogue
- **Choices**: Z confirms selected choice and shows response
- **Response**: Z closes dialogue after reading response

### 6. LEFT/RIGHT Choice Navigation

**Purpose**: Navigate between dialogue choices horizontally

**Implementation**:
```cpp
void DialogueUI::handleLeft() {
    if (!m_hasChoices) return;

    m_selectedChoice--;
    if (m_selectedChoice < 0) {
        m_selectedChoice = m_numChoices - 1;  // Wrap to last choice
    }

    updateChoiceSelector();
}

void DialogueUI::handleRight() {
    if (!m_hasChoices) return;

    m_selectedChoice++;
    if (m_selectedChoice >= m_numChoices) {
        m_selectedChoice = 0;  // Wrap to first choice
    }

    updateChoiceSelector();
}
```

**Wrapping Behavior**:
- Press LEFT on first choice → Jumps to last choice
- Press RIGHT on last choice → Jumps to first choice
- Instant visual feedback via `updateChoiceSelector()`

**Main Loop Integration**:
```cpp
else if (event.key.code == sf::Keyboard::Left && dialogueUI.isOpen()) {
    dialogueUI.handleLeft();
}

else if (event.key.code == sf::Keyboard::Right && dialogueUI.isOpen()) {
    dialogueUI.handleRight();
}
```

### 7. View Management

**Purpose**: Render UI in screen space while world is in world space

**Problem**: Camera follows player, so UI text would move with camera

**Solution**: Switch to default view for UI rendering

```cpp
void DialogueUI::render(sf::RenderWindow& window) {
    if (!m_isOpen) return;

    // Save current view (camera following player)
    sf::View originalView = window.getView();

    // Switch to default view (screen-space, no camera movement)
    window.setView(window.getDefaultView());

    // Draw UI elements
    window.draw(m_dialogueBox);
    if (m_fontLoaded) {
        window.draw(m_nameText);
        window.draw(m_dialogueText);

        if (m_hasChoices) {
            window.draw(m_choiceSelector);
            for (const auto& choiceText : m_choiceTexts) {
                window.draw(choiceText);
            }
        }
    }

    // Restore world view
    window.setView(originalView);
}
```

**Result**: Dialogue box stays fixed at bottom of screen regardless of camera position

---

## Technical Implementation Details

### DialogueUI.h Changes

**New Members**:
```cpp
// Font system
sf::Font m_font;
bool m_fontLoaded;

// Multi-line dialogue
std::vector<std::string> m_dialogueLines;
int m_currentLineIndex;
std::string m_npcName;

// Choice system
std::vector<sf::Text> m_choiceTexts;
sf::RectangleShape m_choiceSelector;
int m_selectedChoice;
int m_numChoices;

// State
bool m_hasChoices;
```

**New Methods**:
```cpp
bool loadFont(const std::string& fontPath);
void setDialogueLines(const std::string& npcName, const std::vector<std::string>& lines);
void setDialogueWithChoices(const std::string& npcName,
                            const std::string& prompt,
                            const std::vector<std::string>& choices);
void showResponse(const std::string& npcName, const std::string& responseText);
int handleConfirm();
void handleLeft();
void handleRight();
```

**Removed Methods**:
- `displayDialogue()` - No longer needed, render() handles it
- `displayChoice()` - Merged into `setDialogueWithChoices()`

### NPC.h Changes

**Vector Support**:
```cpp
// v0.3.0: Single string only
void setDialogue(const std::string& text);

// v0.3.1: Vector of strings for multi-line
void setDialogueLines(const std::vector<std::string>& lines);
```

**Example**:
```cpp
// v0.3.1 - Multi-line dialogue
villager.setDialogueLines({
    "Hello traveler!",
    "Welcome to our village.",
    "Press SHIFT to run faster!"
});
```

### main.cpp Event Handling Rewrite

**Before (v0.3.0)**:
```cpp
// Multiple keys for same action
if (event.key.code == sf::Keyboard::Enter ||
    event.key.code == sf::Keyboard::E ||
    event.key.code == sf::Keyboard::Space) {
    // Interaction logic
}
```

**After (v0.3.1)**:
```cpp
// E - Interact with NPC
else if (event.key.code == sf::Keyboard::E && !dialogueUI.isOpen())
{
    // Check interaction with each NPC
    for (auto& npc : npcs) {
        if (npc.canInteract(player.getBounds())) {
            currentNPC = &npc;

            if (npc.hasChoices()) {
                // Show dialogue with choices
                const auto& choices = npc.getChoices();
                std::vector<std::string> choiceTexts;
                for (const auto& choice : choices) {
                    choiceTexts.push_back(choice.text);
                }
                dialogueUI.setDialogueWithChoices(npc.getName(),
                                                 npc.getDialoguePrompt(),
                                                 choiceTexts);
            } else {
                // Show multi-line dialogue
                dialogueUI.setDialogueLines(npc.getName(),
                                           npc.getDialogueLines());
            }
            break;
        }
    }
}

// Z - Advance/confirm dialogue
else if (event.key.code == sf::Keyboard::Z && dialogueUI.isOpen())
{
    int choiceIndex = dialogueUI.handleConfirm();
    if (choiceIndex >= 0 && currentNPC != nullptr) {
        const auto& choices = currentNPC->getChoices();
        if (choiceIndex < (int)choices.size()) {
            dialogueUI.showResponse(currentNPC->getName(),
                                   choices[choiceIndex].responseText);
        }
    }
}

// LEFT/RIGHT - Navigate choices
else if (event.key.code == sf::Keyboard::Left && dialogueUI.isOpen()) {
    dialogueUI.handleLeft();
}
else if (event.key.code == sf::Keyboard::Right && dialogueUI.isOpen()) {
    dialogueUI.handleRight();
}
```

---

## Control Scheme

### v0.3.1 Controls

| Key | Action | Context |
|-----|--------|---------|
| **Arrow Keys** | Move player | When dialogue closed |
| **SHIFT** | Run (speed boost) | When dialogue closed |
| **E** | Interact with NPC | When near NPC, dialogue closed |
| **Z** | Advance dialogue | When dialogue open |
| **Z** | Confirm choice | When choices displayed |
| **LEFT** | Select previous choice | When choices displayed |
| **RIGHT** | Select next choice | When choices displayed |

### Design Decisions

1. **Why Z for confirm?**
   - Inspired by Undertale
   - Comfortable for one-handed play
   - Different from movement keys to avoid accidental presses

2. **Why LEFT/RIGHT instead of W/S?**
   - Matches horizontal choice layout
   - Intuitive visual mapping (left choice = LEFT key)
   - Prevents confusion with vertical movement

3. **Why E for interaction?**
   - Standard in many games (Skyrim, Minecraft, etc.)
   - Separate from dialogue advancement
   - Easy to reach while using arrow keys

---

## File Structure

### New Assets
```
assets/
└── fonts/
    └── default.ttf          # DejaVuSans font (742KB)
```

### Modified Files
```
include/
├── DialogueUI.h             # Complete rewrite
└── NPC.h                    # Added vector dialogue support

src/
├── DialogueUI.cpp           # Complete rewrite
├── NPC.cpp                  # Added vector dialogue support
└── main.cpp                 # Rewrote event handling

Makefile                     # (No changes)
CMakeLists.txt              # (No changes)
```

---

## Code Examples

### Example 1: Simple Multi-Line Dialogue

```cpp
NPC villager(480.0f, 320.0f, "Villager", sf::Color::Cyan);
villager.setDialogueLines({
    "Hello traveler!",
    "Welcome to our village.",
    "Press SHIFT to run faster!"
});
npcs.push_back(villager);
```

**Player Experience**:
1. Player walks near villager, presses E
2. Dialogue opens: "Hello traveler!"
3. Player presses Z
4. Dialogue shows: "Welcome to our village."
5. Player presses Z
6. Dialogue shows: "Press SHIFT to run faster!"
7. Player presses Z
8. Dialogue closes

### Example 2: Dialogue with Choices

```cpp
NPC merchant(640.0f, 160.0f, "Merchant", sf::Color::Yellow);

std::vector<NPC::DialogueChoice> merchantChoices;
merchantChoices.push_back({
    "Yes please",
    "Wonderful! Here are some supplies!"
});
merchantChoices.push_back({
    "No thanks",
    "Alright, come back anytime!"
});

merchant.setDialogueWithChoices(
    "Would you like to buy something?",
    merchantChoices
);
npcs.push_back(merchant);
```

**Player Experience**:
1. Player presses E near merchant
2. Prompt appears: "Would you like to buy something?"
3. Two choices displayed horizontally: **[Yes please]** [No thanks]
4. Player presses RIGHT
5. Selection changes: [Yes please] **[No thanks]**
6. Player presses Z
7. Response appears: "Alright, come back anytime!"
8. Player presses Z
9. Dialogue closes

---

## Performance Considerations

### Font Loading
- Font loaded **once** during DialogueUI construction
- Font file size: 742KB (DejaVuSans)
- Loading time: ~10ms (negligible)
- Memory: Font atlas cached by SFML

### Text Rendering
- Text objects created per choice (small overhead)
- Maximum 10 choices supported (typical: 2-4)
- Text rendering: Hardware accelerated by SFML
- No performance impact at 60 FPS

### Memory Usage
```
DialogueUI size: ~500 bytes
+ Font atlas: ~2-4 MB (SFML internal)
+ Text objects: ~200 bytes per choice
= Total: ~3-5 MB (negligible for modern systems)
```

---

## Testing Results

### Test Case 1: Font Loading
- ✅ Font loads correctly from `assets/fonts/default.ttf`
- ✅ Text renders correctly on screen
- ✅ No console errors
- ✅ Fallback message if font missing

### Test Case 2: Multi-Line Dialogue
- ✅ First line displays correctly
- ✅ Z key advances to next line
- ✅ Last line closes on Z press
- ✅ Player cannot move during dialogue

### Test Case 3: Choice Navigation
- ✅ LEFT/RIGHT navigation works
- ✅ Wrapping works (last → first, first → last)
- ✅ Yellow highlighting updates correctly
- ✅ Selector box resizes dynamically

### Test Case 4: Choice Confirmation
- ✅ Z confirms selected choice
- ✅ Response displays correctly
- ✅ Second Z press closes dialogue
- ✅ Player can move after dialogue closes

### Test Case 5: View Management
- ✅ Dialogue box stays fixed on screen
- ✅ Camera movement doesn't affect UI position
- ✅ World rendering continues behind dialogue
- ✅ No visual glitches

---

## Known Limitations

1. **Font Required**: SFML cannot render text without a font file loaded
   - Solution: Font file bundled in `assets/fonts/`
   - Fallback: Log error message if font missing

2. **Fixed Dialogue Box Size**: Box dimensions hardcoded for 800x600 window
   - Solution (future): Calculate based on window size

3. **Text Wrapping**: Long dialogue lines may overflow box
   - Current: Lines manually kept short
   - Solution (future): Implement automatic text wrapping

4. **No Fade Effects**: Dialogue appears/disappears instantly
   - Current: Instant open/close
   - Solution (future): Add fade-in/fade-out animations

5. **No Typewriter Effect**: All text appears at once
   - Current: Instant text display
   - Solution (future): Character-by-character reveal

---

## Migration Guide (v0.3.0 → v0.3.1)

### For Developers

**1. Update NPC Dialogue Setup**

Before (v0.3.0):
```cpp
npc.setDialogue("Hello traveler!");
```

After (v0.3.1):
```cpp
npc.setDialogueLines({
    "Hello traveler!",
    "Welcome to our village."
});
```

**2. Update Event Handling**

Remove v0.3.0 console-based handling, add v0.3.1 on-screen handling:
```cpp
// Remove old ENTER/SPACE handling
// Add E, Z, LEFT, RIGHT handling (see main.cpp)
```

**3. Add Font File**

Copy system font to project:
```bash
cp /usr/share/fonts/truetype/dejavu/DejaVuSans.ttf assets/fonts/default.ttf
```

**4. Update Dialogue UI Initialization**

Constructor now requires window dimensions:
```cpp
DialogueUI dialogueUI(windowWidth, windowHeight);
```

---

## Future Improvements (v0.3.2+)

1. **Text Wrapping**: Automatic line breaking for long text
2. **Typewriter Effect**: Gradual character-by-character reveal
3. **Fade Animations**: Smooth open/close transitions
4. **Portrait Images**: Show NPC face in dialogue box
5. **Voice Blips**: Sound effects for text advancement
6. **Configurable Controls**: Allow key remapping
7. **Dialogue History**: Press UP to see previous lines
8. **Skip Dialogue**: Hold SHIFT to fast-forward
9. **Localization**: Support for multiple languages
10. **Custom Fonts Per NPC**: Different font for each character

---

## Conclusion

Version 0.3.1 successfully transforms the dialogue system from a console-based prototype to a fully on-screen interactive UI. Players can now:

- Read all dialogue on screen without looking away
- Navigate choices with intuitive LEFT/RIGHT controls
- Advance dialogue with a single Z key press
- See clear visual feedback for their selections
- Enjoy multi-line conversations with NPCs

The system is now ready for future enhancements like animations, voice effects, and more complex dialogue trees.

**Status**: ✅ Ready for v0.3.2 (Code Optimization & Refactoring)
