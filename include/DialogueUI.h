#ifndef DIALOGUEUI_H
#define DIALOGUEUI_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>
#include "NPC.h"

/**
 * DialogueUI Class
 *
 * Handles the visual display of NPC dialogue and player choices.
 * Features:
 * - Text box overlay at bottom of screen
 * - NPC name display
 * - Dialogue text display
 * - Multiple choice selection with keyboard
 * - Visual feedback for selected choice
 */
class DialogueUI {
public:
    /**
     * Constructs the dialogue UI
     * @param windowWidth Width of game window
     * @param windowHeight Height of game window
     */
    DialogueUI(float windowWidth, float windowHeight);

    /**
     * Show simple dialogue (no choices)
     * @param npcName Name of the NPC speaking
     * @param text Dialogue text to display
     */
    void showDialogue(const std::string& npcName, const std::string& text);

    /**
     * Show dialogue with choices
     * @param npcName Name of the NPC speaking
     * @param prompt The question or prompt
     * @param choices Available choices for player
     */
    void showDialogueWithChoices(const std::string& npcName,
                                  const std::string& prompt,
                                  const std::vector<NPC::DialogueChoice>& choices);

    /**
     * Show NPC's response after player makes a choice
     * @param npcName Name of the NPC speaking
     * @param responseText The NPC's response
     */
    void showResponse(const std::string& npcName, const std::string& responseText);

    /**
     * Close/hide the dialogue UI
     */
    void close();

    /**
     * Check if dialogue is currently open
     * @return True if dialogue is visible
     */
    bool isOpen() const;

    /**
     * Handle input for navigating choices
     * @param event SFML event to process
     * @return Choice index if player confirmed a choice, -1 otherwise
     */
    int handleInput(const sf::Event& event);

    /**
     * Render the dialogue UI
     * @param window SFML window to draw to
     * @param view Camera view (dialogue renders in screen space, not world space)
     */
    void render(sf::RenderWindow& window, const sf::View& worldView);

private:
    // Window dimensions
    float m_windowWidth;
    float m_windowHeight;

    // UI elements
    sf::RectangleShape m_dialogueBox;   // Background box
    sf::Font m_font;                    // Font for text (using SFML default for now)
    sf::Text m_nameText;                // NPC name
    sf::Text m_dialogueText;            // Dialogue content
    std::vector<sf::Text> m_choiceTexts;  // Choice options
    sf::RectangleShape m_choiceSelector;  // Highlight for selected choice

    // State
    bool m_isOpen;
    bool m_hasChoices;
    int m_selectedChoice;
    int m_numChoices;

    /**
     * Initialize text formatting
     */
    void setupText();

    /**
     * Wrap text to fit within dialogue box width
     * @param text Text to wrap
     * @param maxWidth Maximum width in pixels
     * @return Wrapped text with newlines
     */
    std::string wrapText(const std::string& text, float maxWidth);
};

#endif // DIALOGUEUI_H
