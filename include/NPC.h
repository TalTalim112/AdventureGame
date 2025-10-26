#ifndef NPC_H
#define NPC_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

/**
 * NPC (Non-Player Character) Class
 *
 * Represents an NPC in the game world that the player can interact with.
 * Features:
 * - Visual representation (triangle shape for now)
 * - Position in world
 * - Dialogue content
 * - Interaction detection (proximity to player)
 * - Future: Movement capability
 */
class NPC {
public:
    /**
     * Dialogue choice structure
     * Represents a choice the player can make in dialogue
     */
    struct DialogueChoice {
        std::string text;           // Text shown for this choice (e.g., "Yes", "No")
        std::string responseText;   // NPC's response if player picks this
    };

    /**
     * Constructs an NPC at a specific position
     * @param x X position in world coordinates
     * @param y Y position in world coordinates
     * @param name Name of the NPC (for identification)
     * @param color Color of the NPC (default blue)
     */
    NPC(float x, float y, const std::string& name, sf::Color color = sf::Color::Blue);

    /**
     * Update NPC state (future: movement AI)
     * @param deltaTime Time since last frame
     */
    void update(float deltaTime);

    /**
     * Render the NPC to the window
     * @param window SFML window to draw to
     */
    void render(sf::RenderWindow& window);

    /**
     * Get NPC's current position
     * @return Vector2f with world position
     */
    sf::Vector2f getPosition() const;

    /**
     * Get NPC's bounding box for interaction detection
     * @return FloatRect representing NPC bounds
     */
    sf::FloatRect getBounds() const;

    /**
     * Set the NPC's dialogue lines (multi-line dialogue without choices)
     * @param lines Vector of dialogue lines (advance with Z)
     */
    void setDialogueLines(const std::vector<std::string>& lines);

    /**
     * Set dialogue with multiple choice options
     * @param prompt The initial dialogue/question
     * @param choices Vector of possible choices
     */
    void setDialogueWithChoices(const std::string& prompt,
                                const std::vector<DialogueChoice>& choices);

    /**
     * Get the dialogue lines (for simple dialogue)
     * @return Vector of dialogue lines
     */
    const std::vector<std::string>& getDialogueLines() const;

    /**
     * Check if this NPC has dialogue choices
     * @return True if dialogue has choices, false for simple dialogue
     */
    bool hasChoices() const;

    /**
     * Get the dialogue prompt (question/initial text)
     * @return The prompt string
     */
    std::string getDialoguePrompt() const;

    /**
     * Get the available dialogue choices
     * @return Vector of DialogueChoice objects
     */
    const std::vector<DialogueChoice>& getChoices() const;

    /**
     * Get NPC's name
     * @return Name string
     */
    std::string getName() const;

    /**
     * Check if player is close enough to interact
     * @param playerBounds Player's bounding box
     * @return True if player is within interaction range
     */
    bool canInteract(const sf::FloatRect& playerBounds) const;

private:
    sf::ConvexShape m_shape;        // Visual representation (triangle)
    sf::Vector2f m_position;        // Position in world
    std::string m_name;             // NPC identifier

    // Dialogue system
    std::vector<std::string> m_dialogueLines;  // Multi-line dialogue
    std::string m_dialoguePrompt;   // Prompt for choice-based dialogue
    std::vector<DialogueChoice> m_choices;  // Available choices
    bool m_hasChoices;              // Whether dialogue has choices

    // Interaction
    float m_interactionRange;       // Distance for interaction (in pixels)

    // Future: Movement
    // sf::Vector2f m_velocity;
    // float m_moveSpeed;
    // bool m_canMove;
};

#endif // NPC_H
