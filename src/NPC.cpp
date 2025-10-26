#include "NPC.h"
#include <cmath>
#include <iostream>

NPC::NPC(float x, float y, const std::string& name, sf::Color color)
    : m_position(x, y)
    , m_name(name)
    , m_dialoguePrompt("")
    , m_hasChoices(false)
    , m_interactionRange(80.0f)  // Can interact within 80 pixels
{
    // Create a triangle shape (pointing up)
    m_shape.setPointCount(3);
    m_shape.setPoint(0, sf::Vector2f(0, -16));   // Top point
    m_shape.setPoint(1, sf::Vector2f(-16, 16));  // Bottom left
    m_shape.setPoint(2, sf::Vector2f(16, 16));   // Bottom right

    // Set color (customizable per NPC)
    m_shape.setFillColor(color);
    m_shape.setOutlineThickness(2.0f);
    m_shape.setOutlineColor(sf::Color::White);

    // Set position
    m_shape.setPosition(m_position);

    std::cout << "NPC created: " << m_name << " at (" << x << ", " << y << ")" << std::endl;
}

void NPC::update(float deltaTime) {
    // Future: Add movement AI here
    // For now, NPCs are stationary
    (void)deltaTime;  // Suppress unused parameter warning
}

void NPC::render(sf::RenderWindow& window) {
    window.draw(m_shape);
}

sf::Vector2f NPC::getPosition() const {
    return m_position;
}

sf::FloatRect NPC::getBounds() const {
    return m_shape.getGlobalBounds();
}

void NPC::setDialogueLines(const std::vector<std::string>& lines) {
    m_dialogueLines = lines;
    m_hasChoices = false;
    m_choices.clear();
}

void NPC::setDialogueWithChoices(const std::string& prompt,
                                 const std::vector<DialogueChoice>& choices) {
    m_dialoguePrompt = prompt;
    m_choices = choices;
    m_hasChoices = true;
}

const std::vector<std::string>& NPC::getDialogueLines() const {
    return m_dialogueLines;
}

bool NPC::hasChoices() const {
    return m_hasChoices;
}

std::string NPC::getDialoguePrompt() const {
    return m_dialoguePrompt;
}

const std::vector<NPC::DialogueChoice>& NPC::getChoices() const {
    return m_choices;
}

std::string NPC::getName() const {
    return m_name;
}

bool NPC::canInteract(const sf::FloatRect& playerBounds) const {
    // Calculate distance between player center and NPC center
    sf::FloatRect npcBounds = getBounds();

    float playerCenterX = playerBounds.left + playerBounds.width / 2.0f;
    float playerCenterY = playerBounds.top + playerBounds.height / 2.0f;
    float npcCenterX = npcBounds.left + npcBounds.width / 2.0f;
    float npcCenterY = npcBounds.top + npcBounds.height / 2.0f;

    float dx = playerCenterX - npcCenterX;
    float dy = playerCenterY - npcCenterY;
    float distance = std::sqrt(dx * dx + dy * dy);

    return distance <= m_interactionRange;
}
