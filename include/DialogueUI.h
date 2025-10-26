#ifndef DIALOGUEUI_H
#define DIALOGUEUI_H

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

/**
 * DialogueUI Class
 *
 * Handles the visual display of NPC dialogue and player choices ON SCREEN.
 * Features:
 * - Text box overlay at bottom of screen
 * - NPC name display
 * - Multi-line dialogue support (press Z to advance)
 * - Horizontal choice layout (LEFT/RIGHT to select)
 * - Visual feedback for selected choice (yellow highlight)
 * - Z key to confirm/advance
 * - Player cannot move during dialogue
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
     * Load a font for text rendering
     * @param fontPath Path to .ttf font file
     * @return True if font loaded successfully
     */
    bool loadFont(const std::string& fontPath);

    /**
     * Set dialogue lines (multiple lines, advance with Z)
     * @param npcName Name of the NPC speaking
     * @param lines Vector of dialogue lines
     */
    void setDialogueLines(const std::string& npcName, const std::vector<std::string>& lines);

    /**
     * Set dialogue with horizontal choices (LEFT/RIGHT to select, Z to confirm)
     * @param npcName Name of the NPC speaking
     * @param prompt The question or prompt
     * @param choices Text for each choice (e.g., ["Yes", "No"])
     */
    void setDialogueWithChoices(const std::string& npcName,
                                const std::string& prompt,
                                const std::vector<std::string>& choices);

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
     * Handle Z key press (advance dialogue or confirm choice)
     * @return Choice index if player confirmed a choice, -1 otherwise
     */
    int handleConfirm();

    /**
     * Handle LEFT arrow (navigate choices left)
     */
    void handleLeft();

    /**
     * Handle RIGHT arrow (navigate choices right)
     */
    void handleRight();

    /**
     * Render the dialogue UI ON SCREEN
     * @param window SFML window to draw to
     */
    void render(sf::RenderWindow& window);

    /**
     * Get the response text for a specific choice index
     * @param choiceIndex Index of the choice
     * @return Response text
     */
    std::string getResponseForChoice(int choiceIndex) const;

private:
    // Window dimensions
    float m_windowWidth;
    float m_windowHeight;

    // UI elements
    sf::RectangleShape m_dialogueBox;   // Background box
    sf::Font m_font;                    // Font for text
    bool m_fontLoaded;                  // Whether font loaded successfully
    sf::Text m_nameText;                // NPC name
    sf::Text m_dialogueText;            // Current dialogue line
    std::vector<sf::Text> m_choiceTexts;  // Choice options (horizontal)
    sf::RectangleShape m_choiceSelector;  // Highlight for selected choice

    // Dialogue state
    bool m_isOpen;
    bool m_hasChoices;
    int m_selectedChoice;
    int m_numChoices;

    // Multi-line dialogue
    std::vector<std::string> m_dialogueLines;
    int m_currentLineIndex;
    std::string m_npcName;

    // Choice responses
    std::vector<std::string> m_choiceResponses;

    /**
     * Update the displayed dialogue text for current line
     */
    void updateDialogueText();

    /**
     * Update choice selector position
     */
    void updateChoiceSelector();
};

#endif // DIALOGUEUI_H
