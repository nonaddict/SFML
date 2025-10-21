#include <SFML/Graphics.hpp>
#include <cmath>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Bouncing Ball Animation");
    
    // Ball
    sf::CircleShape ball(30);
    ball.setFillColor(sf::Color::Red);
    ball.setOrigin(30, 30);  // Center origin
    
    // Physics variables
    sf::Vector2f position(400, 100);
    sf::Vector2f velocity(200, 0);  // Start moving right
    float gravity = 500.0f;
    float damping = 0.8f;  // Energy loss on bounce
    
    // For pulsing effect
    float pulseTime = 0;
    
    sf::Clock clock;
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
            
            // Click to reset ball
            if (event.type == sf::Event::MouseButtonPressed) {
                position = sf::Vector2f(event.mouseButton.x, event.mouseButton.y);
                velocity = sf::Vector2f(0, 0);
            }
        }
        
        float dt = clock.restart().asSeconds();
        pulseTime += dt;
        
        // Apply gravity
        velocity.y += gravity * dt;
        
        // Update position
        position += velocity * dt;
        
        // Bounce off walls
        if (position.x - 30 < 0) {  // Left wall
            position.x = 30;
            velocity.x = -velocity.x * damping;
        }
        if (position.x + 30 > 800) {  // Right wall
            position.x = 770;
            velocity.x = -velocity.x * damping;
        }
        if (position.y + 30 > 600) {  // Floor
            position.y = 570;
            velocity.y = -velocity.y * damping;
            
            // Stop bouncing if too slow
            if (std::abs(velocity.y) < 50) {
                velocity.y = 0;
            }
        }
        
        // Pulsing size effect
        float scale = 1.0f + 0.2f * std::sin(pulseTime * 5.0f);
        ball.setScale(scale, scale);
        
        // Color changes based on speed
        float speed = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
        int colorValue = std::min(255, (int)(speed / 3));
        ball.setFillColor(sf::Color(255, 255 - colorValue, 255 - colorValue));
        
        ball.setPosition(position);
        
        window.clear(sf::Color(20, 20, 30));
        window.draw(ball);
        window.display();
    }
    
    return 0;
}

// ANIMATION TECHNIQUES:
// 1. Scale: ball.setScale(x, y) - Make bigger/smaller
//    - Use sin/cos for pulsing effects
//
// 2. Color change: Dynamically change color based on state
//    - Fast = red, slow = white
//
// 3. Physics: velocity += acceleration * dt
//    - position += velocity * dt
//
// 4. Damping: Multiply velocity by <1.0 to lose energy
//
// 5. Origin matters: setOrigin(radius, radius) makes rotation/scale from center