#include <SFML/Graphics.hpp>
#include <sstream>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Collect the Coins!");
    
    // Load font (you need a .ttf file)
    // Download a free font or use system font
    sf::Font font;
    if (!font.loadFromFile("C:/Windows/Fonts/arial.ttf")) {
        // If font fails, the program will still run but text won't show
        // On Windows: "C:/Windows/Fonts/arial.ttf"
        // On Mac: "/System/Library/Fonts/Helvetica.ttc"
    }
    
    // Player
    sf::RectangleShape player(sf::Vector2f(40, 40));
    player.setFillColor(sf::Color::Green);
    player.setPosition(400, 300);
    
    // Coin
    sf::CircleShape coin(15);
    coin.setFillColor(sf::Color::Yellow);
    coin.setPosition(rand() % 750, rand() % 550);
    
    // Score
    int score = 0;
    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setCharacterSize(30);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10, 10);
    
    // Instructions
    sf::Text instructions;
    instructions.setFont(font);
    instructions.setCharacterSize(20);
    instructions.setFillColor(sf::Color(200, 200, 200));
    instructions.setString("Use WASD to move! Collect coins!");
    instructions.setPosition(10, 560);
    
    sf::Clock clock;
    float speed = 300.0f;
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        float dt = clock.restart().asSeconds();
        
        // Movement
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::W))
            player.move(0, -speed * dt);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::S))
            player.move(0, speed * dt);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::A))
            player.move(-speed * dt, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::D))
            player.move(speed * dt, 0);
        
        // Keep in bounds
        sf::Vector2f pos = player.getPosition();
        pos.x = std::max(0.0f, std::min(760.0f, pos.x));
        pos.y = std::max(0.0f, std::min(560.0f, pos.y));
        player.setPosition(pos);
        
        // Collision detection (simple rectangle overlap)
        sf::FloatRect playerBounds = player.getGlobalBounds();
        sf::FloatRect coinBounds = coin.getGlobalBounds();
        
        if (playerBounds.intersects(coinBounds)) {
            score++;
            // Respawn coin at random position
            coin.setPosition(rand() % 750, rand() % 550);
        }
        
        // Update score text
        std::stringstream ss;
        ss << "Score: " << score;
        scoreText.setString(ss.str());
        
        window.clear(sf::Color(30, 30, 50));
        window.draw(player);
        window.draw(coin);
        window.draw(scoreText);
        window.draw(instructions);
        window.display();
    }
    
    return 0;
}

// TEXT AND FONTS:
// 1. sf::Font: Load a .ttf font file
// 2. sf::Text: Create text object
//    - setFont(), setCharacterSize(), setFillColor(), setString()
//
// COLLISION DETECTION:
// - getGlobalBounds(): Get rectangle around shape
// - intersects(): Check if two rectangles overlap
//
// STRING FORMATTING:
// - Use stringstream to build strings with variables
// - ss << "Score: " << score;