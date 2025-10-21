#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Mouse Interaction");
    
    sf::CircleShape player(25);
    player.setFillColor(sf::Color::Cyan);
    player.setOrigin(25, 25);  // Set origin to center (for rotation)
    player.setPosition(400, 300);
    
    std::vector<sf::CircleShape> trail;
    
    sf::Clock clock;
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            // Click to create a circle
            if (event.type == sf::Event::MouseButtonPressed) {
                if (event.mouseButton.button == sf::Mouse::Left) {
                    sf::CircleShape dot(5);
                    dot.setFillColor(sf::Color::Yellow);
                    dot.setPosition(event.mouseButton.x, event.mouseButton.y);
                    trail.push_back(dot);
                }
            }
        }
        
        float dt = clock.restart().asSeconds();
        
        // Get mouse position
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePos(mousePixel.x, mousePixel.y);
        
        // Make player follow mouse smoothly
        sf::Vector2f playerPos = player.getPosition();
        sf::Vector2f direction = mousePos - playerPos;
        float distance = std::sqrt(direction.x * direction.x + direction.y * direction.y);
        
        if (distance > 5.0f) {  // Only move if far from mouse
            direction /= distance;  // Normalize
            player.move(direction.x * 300.0f * dt, direction.y * 300.0f * dt);
        }
        
        // Rotate player to face mouse
        float angle = std::atan2(direction.y, direction.x) * 180.0f / 3.14159f;
        player.setRotation(angle);
        
        window.clear(sf::Color(15, 15, 25));
        
        // Draw trail
        for (const auto& dot : trail) {
            window.draw(dot);
        }
        
        window.draw(player);
        window.display();
    }
    
    return 0;
}

// MOUSE INPUT:
// 1. sf::Mouse::getPosition(window): Get mouse x, y coordinates
// 2. event.type == sf::Event::MouseButtonPressed: Detect clicks
// 3. event.mouseButton.button: Which button? Left, Right, Middle
//
// ADVANCED:
// - setOrigin(): Changes the "pivot point" for rotation
// - setRotation(): Rotates the shape (in degrees)
// - Vector math: Calculate direction from A to B
// - Normalize: Make vector length = 1 for direction only