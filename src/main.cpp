/*
 * Adventure Game - Main Entry Point
 *
 * This is the main file that starts the game.
 * It handles:
 * - Creating the game window
 * - Running the main game loop (update/render cycle)
 * - Handling window events (close, keyboard input)
 */

#include <SFML/Graphics.hpp>
#include <iostream>
#include <vector>
#include "Player.h"
#include "TileMap.h"
#include "Camera.h"
#include "NPC.h"
#include "DialogueUI.h"

int main()
{
    // Create the main game window
    // 800x600 is a good starting resolution for a 2D game
    sf::RenderWindow window(sf::VideoMode(800, 600), "Adventure Game");

    // Limit frame rate to 60 FPS for smooth gameplay
    window.setFramerateLimit(60);

    // Create a larger, decorated tile map (40x30 tiles = 1280x960 pixels)
    TileMap tileMap(40, 30, 32);

    // Create a decorated level with variety
    for (int y = 0; y < 30; y++) {
        for (int x = 0; x < 40; x++) {
            // ===== BORDER WALLS =====
            if (x == 0 || x == 39 || y == 0 || y == 29) {
                tileMap.setTile(x, y, TileType::WALL);
            }

            // ===== DIRT PATHS =====
            // Main horizontal path
            else if (y == 10 && x >= 1 && x <= 38) {
                tileMap.setTile(x, y, TileType::DIRT);
            }
            // Vertical path connecting to horizontal
            else if (x == 20 && y >= 1 && y <= 28) {
                tileMap.setTile(x, y, TileType::DIRT);
            }
            // Small side path
            else if (y == 20 && x >= 20 && x <= 30) {
                tileMap.setTile(x, y, TileType::DIRT);
            }

            // ===== WATER FEATURES =====
            // Lake in top-right
            else if (x >= 28 && x <= 35 && y >= 3 && y <= 8) {
                tileMap.setTile(x, y, TileType::WATER);
            }
            // Small pond bottom-left
            else if (x >= 5 && x <= 8 && y >= 22 && y <= 25) {
                tileMap.setTile(x, y, TileType::WATER);
            }

            // ===== STONE/ROCK FEATURES =====
            // Rock formation top-left
            else if (x >= 3 && x <= 5 && y >= 3 && y <= 5) {
                tileMap.setTile(x, y, TileType::STONE);
            }
            // Stone path accent near water
            else if (x >= 27 && x <= 27 && y >= 9 && y <= 9) {
                tileMap.setTile(x, y, TileType::STONE);
            }

            // ===== BUILDING/WALL STRUCTURES =====
            // Small house outline (bottom-right)
            else if ((x >= 32 && x <= 37 && (y == 22 || y == 27)) ||
                     (y >= 22 && y <= 27 && (x == 32 || x == 37))) {
                tileMap.setTile(x, y, TileType::WALL);
            }
            // Leave door opening
            else if (x == 32 && y == 24) {
                tileMap.setTile(x, y, TileType::DIRT);
            }

            // ===== MORE DIRT ACCENTS =====
            // Random dirt patches for variety
            else if ((x >= 10 && x <= 12 && y >= 5 && y <= 6) ||
                     (x >= 15 && x <= 16 && y >= 15 && y <= 16) ||
                     (x >= 25 && x <= 26 && y >= 12 && y <= 13)) {
                tileMap.setTile(x, y, TileType::DIRT);
            }

            // Everything else is grass (default)
        }
    }

    // Create the player in a safe location on the horizontal dirt path
    // Tile (8, 10) = (8*32, 10*32) = (256, 320) pixels - on the dirt path
    Player player(256.0f, 320.0f);  // On horizontal dirt path, safe area

    // Set world boundaries to match the tile map
    player.setWorldBounds(tileMap.getBounds());

    // Enable tile-based collision
    player.setTileMap(&tileMap);

    // Create camera system
    Camera camera(800.0f, 600.0f);  // Match window size
    camera.setWorldBounds(tileMap.getBounds());  // Prevent camera from showing outside world
    camera.setDeadzone(120.0f, 90.0f);  // Deadzone: 120x90 pixels (comfortable movement area)
    camera.setLerpSpeed(0.15f);  // Smooth camera movement
    camera.setPosition(player.getCenter());  // Start camera on player

    // Create NPCs with dialogue - each with different colors
    std::vector<NPC> npcs;

    // NPC 1: Friendly villager near spawn (CYAN/Light Blue) - Multi-line dialogue
    NPC villager(480.0f, 320.0f, "Villager", sf::Color::Cyan);
    villager.setDialogueLines({
        "Hello traveler!",
        "Welcome to our village.",
        "Press SHIFT to run faster!"
    });
    npcs.push_back(villager);

    // NPC 2: Merchant with choice dialogue (YELLOW/Gold)
    NPC merchant(640.0f, 160.0f, "Merchant", sf::Color::Yellow);
    std::vector<NPC::DialogueChoice> merchantChoices;
    merchantChoices.push_back({"Yes please", "Wonderful! Here are some supplies!"});
    merchantChoices.push_back({"No thanks", "Alright, come back anytime!"});
    merchant.setDialogueWithChoices("Would you like to buy something?", merchantChoices);
    npcs.push_back(merchant);

    // NPC 3: Guard near the house (RED)
    NPC guard(1088.0f, 768.0f, "Guard", sf::Color::Red);
    std::vector<NPC::DialogueChoice> guardChoices;
    guardChoices.push_back({"Exploring", "A wanderer! Be careful out there!"});
    guardChoices.push_back({"Treasure!", "Try checking near the lake!"});
    guard.setDialogueWithChoices("What brings you here, stranger?", guardChoices);
    npcs.push_back(guard);

    // Create dialogue UI
    DialogueUI dialogueUI(800.0f, 600.0f);

    // Dialogue state tracking
    NPC* currentNPC = nullptr;
    int lastChoiceIndex = -1;

    // Clock for delta time calculation
    // Delta time = time since last frame, makes movement smooth and consistent
    sf::Clock clock;

    std::cout << "==========================================" << std::endl;
    std::cout << "  Adventure Game v0.3.1" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD or Arrow Keys - Move" << std::endl;
    std::cout << "  SHIFT - Run (faster movement)" << std::endl;
    std::cout << "  E - Talk to NPCs" << std::endl;
    std::cout << "  Z - Advance dialogue / Confirm choice" << std::endl;
    std::cout << "  LEFT/RIGHT Arrows - Choose dialogue option" << std::endl;
    std::cout << "  ESC - Quit" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << "[Game] " << npcs.size() << " NPCs in world" << std::endl;
    std::cout << "==========================================" << std::endl;

    // Main game loop - this runs until the window is closed
    while (window.isOpen())
    {
        // Calculate delta time (time since last frame)
        float deltaTime = clock.restart().asSeconds();

        // ===== EVENT HANDLING =====
        // Check for window events (close button, keyboard, mouse, etc.)
        sf::Event event;
        while (window.pollEvent(event))
        {
            // If user clicks the X button, close the window
            if (event.type == sf::Event::Closed)
                window.close();

            // Handle key presses
            if (event.type == sf::Event::KeyPressed)
            {
                // ESC - Quit game
                if (event.key.code == sf::Keyboard::Escape) {
                    window.close();
                }

                // E - Talk to NPCs (only when not in dialogue)
                else if (event.key.code == sf::Keyboard::E && !dialogueUI.isOpen())
                {
                    // Check if player is near any NPC
                    for (auto& npc : npcs)
                    {
                        if (npc.canInteract(player.getBounds()))
                        {
                            currentNPC = &npc;
                            // Show appropriate dialogue
                            if (npc.hasChoices())
                            {
                                // Convert DialogueChoice vector to simple string vector for UI
                                std::vector<std::string> choiceTexts;
                                for (const auto& choice : npc.getChoices()) {
                                    choiceTexts.push_back(choice.text);
                                }
                                dialogueUI.setDialogueWithChoices(
                                    npc.getName(),
                                    npc.getDialoguePrompt(),
                                    choiceTexts
                                );
                            }
                            else
                            {
                                dialogueUI.setDialogueLines(npc.getName(), npc.getDialogueLines());
                            }
                            break;
                        }
                    }
                }

                // Z - Advance dialogue or confirm choice (only when dialogue is open)
                else if (event.key.code == sf::Keyboard::Z && dialogueUI.isOpen())
                {
                    int choiceIndex = dialogueUI.handleConfirm();
                    // If player made a choice
                    if (choiceIndex >= 0 && currentNPC != nullptr)
                    {
                        // Show NPC's response
                        const auto& choices = currentNPC->getChoices();
                        if (choiceIndex < (int)choices.size())
                        {
                            dialogueUI.showResponse(currentNPC->getName(),
                                                   choices[choiceIndex].responseText);
                        }
                    }
                }

                // LEFT - Navigate choices left (only during dialogue with choices)
                else if (event.key.code == sf::Keyboard::Left && dialogueUI.isOpen())
                {
                    dialogueUI.handleLeft();
                }

                // RIGHT - Navigate choices right (only during dialogue with choices)
                else if (event.key.code == sf::Keyboard::Right && dialogueUI.isOpen())
                {
                    dialogueUI.handleRight();
                }
            }
        }

        // ===== UPDATE =====
        // Update game logic here

        // Only allow player movement when dialogue is closed
        if (!dialogueUI.isOpen())
        {
            player.handleInput();
            player.update(deltaTime);
            camera.update(player.getCenter(), deltaTime);
        }

        // Update NPCs
        for (auto& npc : npcs)
        {
            npc.update(deltaTime);
        }

        // ===== RENDER =====
        // Clear the screen with a background color
        window.clear(sf::Color::Black);

        // Set the camera view for rendering
        window.setView(camera.getView());

        // Draw everything (in order: back to front)
        tileMap.render(window);  // Draw tile map first (background)

        // Draw NPCs
        for (auto& npc : npcs)
        {
            npc.render(window);
        }

        player.render(window);   // Draw player on top

        // Draw UI (dialogue) in screen space (not world space)
        dialogueUI.render(window);

        // Display everything we just drew
        window.display();
    }

    std::cout << "Game closing... Thanks for playing!" << std::endl;
    return 0;
}
