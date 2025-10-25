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
#include "Player.h"

int main()
{
    // Create the main game window
    // 800x600 is a good starting resolution for a 2D game
    sf::RenderWindow window(sf::VideoMode(800, 600), "Adventure Game");

    // Limit frame rate to 60 FPS for smooth gameplay
    window.setFramerateLimit(60);

    // Create the player at the center of the screen
    Player player(400.0f - 16.0f, 300.0f - 16.0f);  // Subtract half size to center it

    // Set world boundaries (player can't leave the window)
    sf::FloatRect worldBounds(0.0f, 0.0f, 800.0f, 600.0f);
    player.setWorldBounds(worldBounds);

    // Clock for delta time calculation
    // Delta time = time since last frame, makes movement smooth and consistent
    sf::Clock clock;

    std::cout << "==================================" << std::endl;
    std::cout << "  Adventure Game Started!" << std::endl;
    std::cout << "==================================" << std::endl;
    std::cout << "Controls:" << std::endl;
    std::cout << "  WASD or Arrow Keys - Move" << std::endl;
    std::cout << "  ESC - Quit" << std::endl;
    std::cout << "==================================" << std::endl;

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

            // If user presses Escape key, close the window
            if (event.type == sf::Event::KeyPressed)
            {
                if (event.key.code == sf::Keyboard::Escape)
                    window.close();
            }
        }

        // ===== UPDATE =====
        // Update game logic here

        // Handle player input and update player
        player.handleInput();
        player.update(deltaTime);

        // ===== RENDER =====
        // Clear the screen with a background color
        window.clear(sf::Color(34, 139, 34));  // Forest green background (like grass!)

        // Draw everything
        player.render(window);

        // Display everything we just drew
        window.display();
    }

    std::cout << "Game closing... Thanks for playing!" << std::endl;
    return 0;
}
