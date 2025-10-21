#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Drawing Shapes");
    
    // Create different shapes
    
    // 1. Circle
    sf::CircleShape circle(50);  // radius = 50
    circle.setFillColor(sf::Color::Red);
    circle.setPosition(100, 100);  // x, y position (top-left corner of bounding box)
    
    // 2. Rectangle
    sf::RectangleShape rect(sf::Vector2f(200, 100));  // width, height
    rect.setFillColor(sf::Color::Green);
    rect.setPosition(300, 150);
    
    // 3. Triangle (using ConvexShape)
    sf::ConvexShape triangle;
    triangle.setPointCount(3);
    triangle.setPoint(0, sf::Vector2f(0, -50));    // top point
    triangle.setPoint(1, sf::Vector2f(-50, 50));   // bottom left
    triangle.setPoint(2, sf::Vector2f(50, 50));    // bottom right
    triangle.setFillColor(sf::Color::Blue);
    triangle.setPosition(650, 400);
    
    // 4. Outlined circle
    sf::CircleShape outlinedCircle(40);
    outlinedCircle.setFillColor(sf::Color::Transparent);
    outlinedCircle.setOutlineColor(sf::Color::Yellow);
    outlinedCircle.setOutlineThickness(5);
    outlinedCircle.setPosition(400, 400);
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        window.clear(sf::Color(30, 30, 30));  // Dark gray background
        
        // Draw everything
        window.draw(circle);
        window.draw(rect);
        window.draw(triangle);
        window.draw(outlinedCircle);
        
        window.display();
    }
    
    return 0;
}

// Key Points:
// - Shapes are created with their size
// - setFillColor() changes the color
// - setPosition() moves them
// - window.draw() actually draws them
// - Colors: sf::Color::Red, Green, Blue, Yellow, White, Black
//   or sf::Color(r, g, b) with values 0-255