#include <SFML/Graphics.hpp>
#include <vector>
#include <iostream>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Labirynt");

    sf::Texture wallTexture;
    if (!wallTexture.loadFromFile("sciana.png")) {
        std::cerr << "Blad: nie moge wczytac sciana.png\n";
        return -1;
    }
    wallTexture.setRepeated(true);

    std::vector<std::vector<int>> map = { 
        {0,0,0,0,0,0,0,0},
        {0,1,1,1,0,1,1,0},
        {0,1,0,1,0,1,0,0}, 
        {0,1,0,1,1,1,1,0}, 
        {0,0,0,0,0,0,1,0}, 
        {0,1,1,1,1,0,1,0}, 
        {0,1,0,0,1,0,1,0}, 
        {0,0,0,0,0,0,0,0} 
    };

    const float tileSize = 100.f;

    std::vector<sf::RectangleShape> walls;

    for (size_t y = 0; y < map.size(); y++) {
        for (size_t x = 0; x < map[y].size(); x++) {
            if (map[y][x] == 1) {
                sf::RectangleShape wall(sf::Vector2f(tileSize, tileSize));
                wall.setPosition(x * tileSize, y * tileSize);
                wall.setTexture(&wallTexture);
                wall.setTextureRect(sf::IntRect(0, 0, tileSize, tileSize));
                walls.push_back(wall);
            }
        }
    }
    sf::Texture PlayerTexture;
    sf::RectangleShape player(sf::Vector2f(50, 50));
    if (!PlayerTexture.loadFromFile("Gracz.png")) {
        std::cerr << "Blad: nie moge wczytac Gracz.png\n";
        return -1;
    }
    player.setPosition(10, 10);
    player.setTexture(&PlayerTexture);
    PlayerTexture.setRepeated(true);

    const float speed = 0.25f;

    while (window.isOpen()) {

        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        sf::Vector2f oldPos = player.getPosition();

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up))
            player.move(0, -speed);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down))
            player.move(0, speed);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left))
            player.move(-speed, 0);
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right))
            player.move(speed, 0);

float x = player.getPosition().x;
float y = player.getPosition().y;

float w = player.getSize().x;
float h = player.getSize().y;

int width  = window.getSize().x;
int height = window.getSize().y;

if (x < 0)
    player.setPosition(0, y);
if (y < 0)
    player.setPosition(x, 0);
if (x + w > width)
    player.setPosition(width - w, y);
if (y + h > height)
    player.setPosition(x, height - h);


        for (auto& w : walls) {
            if (player.getGlobalBounds().intersects(w.getGlobalBounds())) {
                player.setPosition(oldPos);
                break;
            }
        }

        window.clear(sf::Color::Black);

        for (auto& w : walls)
            window.draw(w);

        window.draw(player);

        window.display();
    }

    return 0;
}
