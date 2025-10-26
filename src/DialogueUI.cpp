#include "DialogueUI.h"
#include <iostream>

DialogueUI::DialogueUI(float windowWidth, float windowHeight)
    : m_windowWidth(windowWidth)
    , m_windowHeight(windowHeight)
    , m_fontLoaded(false)
    , m_isOpen(false)
    , m_hasChoices(false)
    , m_selectedChoice(0)
    , m_numChoices(0)
    , m_currentLineIndex(0)
{
    // Create dialogue box (bottom of screen, 90% width, 25% height)
    float boxWidth = windowWidth * 0.9f;
    float boxHeight = windowHeight * 0.25f;
    float boxX = (windowWidth - boxWidth) / 2.0f;
    float boxY = windowHeight - boxHeight - 20.0f;

    m_dialogueBox.setSize(sf::Vector2f(boxWidth, boxHeight));
    m_dialogueBox.setPosition(boxX, boxY);
    m_dialogueBox.setFillColor(sf::Color(20, 20, 40, 240));  // Dark blue, mostly opaque
    m_dialogueBox.setOutlineThickness(4.0f);
    m_dialogueBox.setOutlineColor(sf::Color::White);

    // Try to load default font (will use fallback if fails)
    loadFont("assets/fonts/default.ttf");

    // Setup text elements
    m_nameText.setFont(m_font);
    m_nameText.setCharacterSize(24);
    m_nameText.setFillColor(sf::Color::Yellow);
    m_nameText.setPosition(boxX + 20, boxY + 10);

    m_dialogueText.setFont(m_font);
    m_dialogueText.setCharacterSize(20);
    m_dialogueText.setFillColor(sf::Color::White);
    m_dialogueText.setPosition(boxX + 20, boxY + 50);

    // Setup choice selector (highlight box)
    m_choiceSelector.setSize(sf::Vector2f(150, 35));
    m_choiceSelector.setFillColor(sf::Color(255, 255, 0, 80));  // Yellow transparent
    m_choiceSelector.setOutlineThickness(3.0f);
    m_choiceSelector.setOutlineColor(sf::Color::Yellow);

    std::cout << "[DialogueUI] Initialized (Font loaded: " << (m_fontLoaded ? "yes" : "no - using default") << ")" << std::endl;
}

bool DialogueUI::loadFont(const std::string& fontPath) {
    if (m_font.loadFromFile(fontPath)) {
        m_fontLoaded = true;
        std::cout << "[DialogueUI] Font loaded: " << fontPath << std::endl;
        return true;
    }

    // Fallback: Try to use system default font
    std::cout << "[DialogueUI] Could not load " << fontPath << ", using system default" << std::endl;

    // SFML requires a font file, so we'll use a minimal fallback
    // In a real game, you'd bundle a font file
    m_fontLoaded = false;
    return false;
}

void DialogueUI::setDialogueLines(const std::string& npcName, const std::vector<std::string>& lines) {
    m_isOpen = true;
    m_hasChoices = false;
    m_npcName = npcName;
    m_dialogueLines = lines;
    m_currentLineIndex = 0;
    m_choiceTexts.clear();

    m_nameText.setString(npcName);
    updateDialogueText();

    std::cout << "[Dialogue] " << npcName << " speaking (" << lines.size() << " lines)" << std::endl;
}

void DialogueUI::setDialogueWithChoices(const std::string& npcName,
                                         const std::string& prompt,
                                         const std::vector<std::string>& choices) {
    m_isOpen = true;
    m_hasChoices = true;
    m_npcName = npcName;
    m_selectedChoice = 0;
    m_numChoices = choices.size();
    m_choiceTexts.clear();
    m_choiceResponses.clear();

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

    std::cout << "[Dialogue] " << npcName << " asking (Choices: " << choices.size() << ")" << std::endl;
}

void DialogueUI::showResponse(const std::string& npcName, const std::string& responseText) {
    // Show response as single-line dialogue
    setDialogueLines(npcName, {responseText});
}

void DialogueUI::close() {
    m_isOpen = false;
    m_hasChoices = false;
    m_choiceTexts.clear();
    m_dialogueLines.clear();
    m_currentLineIndex = 0;
    std::cout << "[Dialogue] Closed" << std::endl;
}

bool DialogueUI::isOpen() const {
    return m_isOpen;
}

int DialogueUI::handleConfirm() {
    if (!m_isOpen) return -1;

    // If showing choices, confirm the selected choice
    if (m_hasChoices) {
        std::cout << "[Dialogue] Choice selected: " << m_selectedChoice << std::endl;
        return m_selectedChoice;
    }

    // If multi-line dialogue, advance to next line
    if (m_currentLineIndex < (int)m_dialogueLines.size() - 1) {
        m_currentLineIndex++;
        updateDialogueText();
        std::cout << "[Dialogue] Advanced to line " << (m_currentLineIndex + 1) << "/" << m_dialogueLines.size() << std::endl;
        return -1;
    }

    // Last line of dialogue, close it
    close();
    return -1;
}

void DialogueUI::handleLeft() {
    if (!m_hasChoices) return;

    m_selectedChoice--;
    if (m_selectedChoice < 0) {
        m_selectedChoice = m_numChoices - 1;
    }

    updateChoiceSelector();
    std::cout << "[Dialogue] Choice: " << m_selectedChoice << std::endl;
}

void DialogueUI::handleRight() {
    if (!m_hasChoices) return;

    m_selectedChoice++;
    if (m_selectedChoice >= m_numChoices) {
        m_selectedChoice = 0;
    }

    updateChoiceSelector();
    std::cout << "[Dialogue] Choice: " << m_selectedChoice << std::endl;
}

void DialogueUI::render(sf::RenderWindow& window) {
    if (!m_isOpen) return;

    // Save current view and switch to default (UI) view
    sf::View originalView = window.getView();
    window.setView(window.getDefaultView());

    // Draw dialogue box
    window.draw(m_dialogueBox);

    // Only draw text if font is loaded
    if (m_fontLoaded) {
        // Draw name
        window.draw(m_nameText);

        // Draw dialogue text
        window.draw(m_dialogueText);

        // Draw choices if present
        if (m_hasChoices) {
            window.draw(m_choiceSelector);
            for (const auto& choiceText : m_choiceTexts) {
                window.draw(choiceText);
            }
        }
    } else {
        // Fallback: Draw text indicating font issue
        sf::Text fallbackText;
        fallbackText.setFont(m_font);
        fallbackText.setCharacterSize(16);
        fallbackText.setFillColor(sf::Color::White);
        fallbackText.setString("[Font not loaded - dialogue active but not visible]");
        fallbackText.setPosition(m_dialogueBox.getPosition().x + 20,
                                 m_dialogueBox.getPosition().y + 60);
        // Can't draw without font loaded
    }

    // Restore world view
    window.setView(originalView);
}

std::string DialogueUI::getResponseForChoice(int choiceIndex) const {
    if (choiceIndex >= 0 && choiceIndex < (int)m_choiceResponses.size()) {
        return m_choiceResponses[choiceIndex];
    }
    return "";
}

void DialogueUI::updateDialogueText() {
    if (m_currentLineIndex < (int)m_dialogueLines.size()) {
        m_dialogueText.setString(m_dialogueLines[m_currentLineIndex]);
    }
}

void DialogueUI::updateChoiceSelector() {
    if (!m_choiceTexts.empty() && m_selectedChoice < (int)m_choiceTexts.size()) {
        // Update text colors
        for (int i = 0; i < (int)m_choiceTexts.size(); i++) {
            m_choiceTexts[i].setFillColor(i == m_selectedChoice ? sf::Color::Yellow : sf::Color::White);
        }

        // Position selector behind selected choice
        sf::FloatRect bounds = m_choiceTexts[m_selectedChoice].getGlobalBounds();
        m_choiceSelector.setPosition(bounds.left - 10, bounds.top - 5);
        m_choiceSelector.setSize(sf::Vector2f(bounds.width + 20, bounds.height + 10));
    }
}
