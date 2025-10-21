#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Move the Square!");
    
    // Create a player (red square)
    sf::RectangleShape player(sf::Vector2f(50, 50));
    player.setFillColor(sf::Color::Red);
    player.setPosition(400, 300);  // Start in center
    
    float speed = 200.0f;  // pixels per second
    
    sf::Clock clock;  // For delta time
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        // Delta time - time since last frame (for smooth movement)
        float dt = clock.restart().asSeconds();
        
        // Keyboard input - WASD or Arrow keys
        sf::Vector2f movement(0.0f, 0.0f);
        
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W) || 
            sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) {
            movement.y -= speed * dt;  // Move up
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S) || 
            sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) {
            movement.y += speed * dt;  // Move down
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A) || 
            sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            movement.x -= speed * dt;  // Move left
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D) || 
            sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            movement.x += speed * dt;  // Move right
        }
        
        // Apply movement
        player.move(movement);
        
        // Keep player in bounds
        sf::Vector2f pos = player.getPosition();
        if (pos.x < 0) player.setPosition(0, pos.y);
        if (pos.y < 0) player.setPosition(pos.x, 0);
        if (pos.x > 750) player.setPosition(750, pos.y);
        if (pos.y > 550) player.setPosition(pos.x, 550);
        
        window.clear(sf::Color(20, 20, 30));
        window.draw(player);
        window.display();
    }
    
    return 0;
}

// KEY CONCEPTS:
// 1. Delta Time (dt): Makes movement frame-rate independent
//    - If game runs at 30 FPS or 120 FPS, speed stays the same
//    - Always multiply movement by dt!
//
// 2. sf::Keyboard::isKeyPressed(): Check if key is held down
//    - Returns true/false
//    - Can check multiple keys at once
//
// 3. player.move(x, y): Moves shape relative to current position
//    - move(10, 0) = move 10 pixels right
//
// 4. player.getPosition(): Gets current position as sf::Vector2f