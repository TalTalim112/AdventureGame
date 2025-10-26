#include "DialogueUI.h"
#include <iostream>

DialogueUI::DialogueUI(float windowWidth, float windowHeight)
    : m_windowWidth(windowWidth)
    , m_windowHeight(windowHeight)
    , m_isOpen(false)
    , m_hasChoices(false)
    , m_selectedChoice(0)
    , m_numChoices(0)
{
    // Create dialogue box (bottom of screen, 80% width, 30% height)
    float boxWidth = windowWidth * 0.8f;
    float boxHeight = windowHeight * 0.3f;
    float boxX = (windowWidth - boxWidth) / 2.0f;
    float boxY = windowHeight - boxHeight - 20.0f;

    m_dialogueBox.setSize(sf::Vector2f(boxWidth, boxHeight));
    m_dialogueBox.setPosition(boxX, boxY);
    m_dialogueBox.setFillColor(sf::Color(20, 20, 40, 230));  // Dark blue, semi-transparent
    m_dialogueBox.setOutlineThickness(3.0f);
    m_dialogueBox.setOutlineColor(sf::Color::White);

    // Note: SFML doesn't include a default font, but we'll use built-in rendering
    // In a real game, you'd load a font file. For now, we'll use simple text.

    setupText();

    std::cout << "DialogueUI initialized" << std::endl;
}

void DialogueUI::setupText() {
    // Setup name text (top-left of dialogue box)
    m_nameText.setCharacterSize(20);
    m_nameText.setFillColor(sf::Color::Yellow);
    m_nameText.setPosition(m_dialogueBox.getPosition().x + 20,
                           m_dialogueBox.getPosition().y + 10);

    // Setup dialogue text
    m_dialogueText.setCharacterSize(16);
    m_dialogueText.setFillColor(sf::Color::White);
    m_dialogueText.setPosition(m_dialogueBox.getPosition().x + 20,
                               m_dialogueBox.getPosition().y + 45);

    // Setup choice selector (highlight box)
    m_choiceSelector.setSize(sf::Vector2f(400, 25));
    m_choiceSelector.setFillColor(sf::Color(100, 100, 150, 100));
    m_choiceSelector.setOutlineThickness(2.0f);
    m_choiceSelector.setOutlineColor(sf::Color::Yellow);
}

void DialogueUI::showDialogue(const std::string& npcName, const std::string& text) {
    m_isOpen = true;
    m_hasChoices = false;
    m_choiceTexts.clear();

    m_nameText.setString(npcName);
    m_dialogueText.setString(wrapText(text, m_dialogueBox.getSize().x - 40));

    std::cout << "Dialogue opened: " << npcName << " - " << text << std::endl;
}

void DialogueUI::showDialogueWithChoices(const std::string& npcName,
                                         const std::string& prompt,
                                         const std::vector<NPC::DialogueChoice>& choices) {
    m_isOpen = true;
    m_hasChoices = true;
    m_selectedChoice = 0;
    m_numChoices = choices.size();
    m_choiceTexts.clear();

    m_nameText.setString(npcName);
    m_dialogueText.setString(wrapText(prompt, m_dialogueBox.getSize().x - 40));

    // Create text objects for each choice
    float choiceStartY = m_dialogueBox.getPosition().y + m_dialogueBox.getSize().y - 100;
    for (size_t i = 0; i < choices.size(); i++) {
        sf::Text choiceText;
        choiceText.setCharacterSize(16);
        choiceText.setFillColor(sf::Color::White);
        choiceText.setString("> " + choices[i].text);
        choiceText.setPosition(m_dialogueBox.getPosition().x + 40,
                              choiceStartY + i * 30);
        m_choiceTexts.push_back(choiceText);
    }

    // Position selector on first choice
    if (!m_choiceTexts.empty()) {
        m_choiceSelector.setPosition(m_choiceTexts[0].getPosition().x - 10,
                                     m_choiceTexts[0].getPosition().y - 3);
    }

    std::cout << "Dialogue with choices opened: " << npcName << " - " << choices.size() << " choices" << std::endl;
}

void DialogueUI::showResponse(const std::string& npcName, const std::string& responseText) {
    // Show response as simple dialogue
    showDialogue(npcName, responseText);
}

void DialogueUI::close() {
    m_isOpen = false;
    m_hasChoices = false;
    m_choiceTexts.clear();
    std::cout << "Dialogue closed" << std::endl;
}

bool DialogueUI::isOpen() const {
    return m_isOpen;
}

int DialogueUI::handleInput(const sf::Event& event) {
    if (!m_isOpen) return -1;

    if (event.type == sf::Event::KeyPressed) {
        // If simple dialogue (no choices), close on any key
        if (!m_hasChoices) {
            if (event.key.code == sf::Keyboard::E ||
                event.key.code == sf::Keyboard::Enter ||
                event.key.code == sf::Keyboard::Space) {
                close();
                return -1;
            }
        }
        // If dialogue with choices, handle selection
        else {
            // Navigate up
            if (event.key.code == sf::Keyboard::Up || event.key.code == sf::Keyboard::W) {
                m_selectedChoice--;
                if (m_selectedChoice < 0) {
                    m_selectedChoice = m_numChoices - 1;
                }
                // Update selector position
                m_choiceSelector.setPosition(m_choiceTexts[m_selectedChoice].getPosition().x - 10,
                                            m_choiceTexts[m_selectedChoice].getPosition().y - 3);
                std::cout << "Choice selected: " << m_selectedChoice << std::endl;
            }
            // Navigate down
            else if (event.key.code == sf::Keyboard::Down || event.key.code == sf::Keyboard::S) {
                m_selectedChoice++;
                if (m_selectedChoice >= m_numChoices) {
                    m_selectedChoice = 0;
                }
                // Update selector position
                m_choiceSelector.setPosition(m_choiceTexts[m_selectedChoice].getPosition().x - 10,
                                            m_choiceTexts[m_selectedChoice].getPosition().y - 3);
                std::cout << "Choice selected: " << m_selectedChoice << std::endl;
            }
            // Confirm choice
            else if (event.key.code == sf::Keyboard::Enter ||
                     event.key.code == sf::Keyboard::E ||
                     event.key.code == sf::Keyboard::Space) {
                std::cout << "Choice confirmed: " << m_selectedChoice << std::endl;
                return m_selectedChoice;
            }
        }
    }

    return -1;
}

void DialogueUI::render(sf::RenderWindow& window, const sf::View& worldView) {
    if (!m_isOpen) return;

    // Save current view and switch to default (UI) view
    sf::View originalView = window.getView();
    window.setView(window.getDefaultView());

    // Draw dialogue box
    window.draw(m_dialogueBox);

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

    // Restore world view
    window.setView(originalView);
}

std::string DialogueUI::wrapText(const std::string& text, float maxWidth) {
    // Simple text wrapping (not perfect, but works for now)
    // In a real game, you'd measure actual text bounds
    std::string result = text;

    // Very basic wrapping: insert newline every ~50 characters near a space
    size_t lineLength = 0;
    for (size_t i = 0; i < result.length(); i++) {
        lineLength++;
        if (lineLength > 50 && result[i] == ' ') {
            result[i] = '\n';
            lineLength = 0;
        }
    }

    return result;
}
