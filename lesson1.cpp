#include <SFML/Graphics.hpp>

int main() {
    // Create a window: width, height, title
    sf::RenderWindow window(sf::VideoMode(800, 600), "My First SFML Window!");
    
    // Main game loop - runs every frame
    while (window.isOpen()) {
        // 1. Handle events (keyboard, mouse, close button)
        sf::Event event;
        while (window.pollEvent(event)) {
            // If user clicks the X button, close window
            if (event.type == sf::Event::Closed) {
                window.close();
            }
        }
        
        // 2. Update game logic (nothing yet!)
        
        // 3. Render/Draw
        window.clear(sf::Color::Black);  // Clear screen to black
        // (we'll draw stuff here later)
        window.display();  // Show what we drew
    }
    
    return 0;
}

// Compile: g++ lesson1.cpp -o lesson1 -lsfml-graphics -lsfml-window -lsfml-system
// Run: ./lesson1