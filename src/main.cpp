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
#include "TileMap.h"
#include "Camera.h"

int main()
{
    // Create the main game window
    // 800x600 is a good starting resolution for a 2D game
    sf::RenderWindow window(sf::VideoMode(800, 600), "Adventure Game");

    // Limit frame rate to 60 FPS for smooth gameplay
    window.setFramerateLimit(60);

    // Create a tile map (25 tiles wide, 18 tiles tall, 32 pixels per tile = 800x576)
    TileMap tileMap(25, 18, 32);

    // Create a simple test level with walls around the edges
    for (int y = 0; y < 18; y++) {
        for (int x = 0; x < 25; x++) {
            // Create border walls
            if (x == 0 || x == 24 || y == 0 || y == 17) {
                tileMap.setTile(x, y, TileType::WALL);
            }
            // Create some obstacles in the middle
            else if ((x == 12 && y > 4 && y < 14) ||  // Vertical wall
                     (y == 9 && x > 6 && x < 12)) {    // Horizontal wall
                tileMap.setTile(x, y, TileType::WALL);
            }
            // Create a water pond
            else if (x >= 18 && x <= 20 && y >= 10 && y <= 12) {
                tileMap.setTile(x, y, TileType::WATER);
            }
            // Create a dirt path
            else if (x >= 5 && x <= 7 && y >= 5 && y <= 15) {
                tileMap.setTile(x, y, TileType::DIRT);
            }
            // Everything else is grass (default)
        }
    }

    // Create the player in a safe location (tile 3, 3 = 96, 96 pixels)
    Player player(96.0f, 96.0f);  // Top-left area, away from obstacles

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

        // Update camera to follow player
        camera.update(player.getCenter(), deltaTime);

        // ===== RENDER =====
        // Clear the screen with a background color
        window.clear(sf::Color::Black);

        // Set the camera view for rendering
        window.setView(camera.getView());

        // Draw everything (in order: back to front)
        tileMap.render(window);  // Draw tile map first (background)
        player.render(window);   // Draw player on top

        // Display everything we just drew
        window.display();
    }

    std::cout << "Game closing... Thanks for playing!" << std::endl;
    return 0;
}
