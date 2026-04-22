#include <SFML/Graphics.hpp>
#include "Scene.h"
#include <optional>
#include <string>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    
    sf::RenderWindow window(sf::VideoMode({ 1280u, 720u }), "Nautilus to Arctic");
    window.setFramerateLimit(60);

    Scene gameScene;
    sf::Clock dtClock;

    float fpsTimer = 0.0f;
    int frameCounter = 0; 

    while (window.isOpen()) {

        float dt = dtClock.restart().asSeconds();

        fpsTimer += dt;
        frameCounter++;

        if (fpsTimer >= 1.0f) {
            window.setTitle("Nautilus to Arctic | FPS: " + std::to_string(frameCounter));
            
            fpsTimer = 0.0f;
            frameCounter = 0;
		}
        
        while (const std::optional event = window.pollEvent()) {
            if (event->is < sf::Event::Closed>()) {
                window.close();
            }
        }

        gameScene.update(dt);

        window.clear();
        gameScene.render(window);
        window.display();
    }
    return 0;
}
