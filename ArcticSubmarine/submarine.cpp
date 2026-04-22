#include "Submarine.h"
#include <iostream>

using namespace std;


Submarine::Submarine() : interiorSprite(interiorTexture)
{
    
    if (!interiorTexture.loadFromFile("resources/submarine.png")) {
        cerr << "ERROR: Failed to load submarine interior!" << endl;
    }
    else {
        interiorTexture.generateMipmap();
        interiorTexture.setSmooth(false);

        interiorSprite.setTexture(interiorTexture, true);

        // Масштабування під вікно 1280x720
        sf::Vector2u imgSize = interiorTexture.getSize();
        if (imgSize.x > 0) {
            float scaleX = 1280.f / (float)imgSize.x;
            float scaleY = 720.f / (float)imgSize.y;
            interiorSprite.setScale({ scaleX, scaleY });
        }
    }

    interiorSprite.setPosition({ 0.f, 0.f });
}

void Submarine::draw(sf::RenderWindow& window) {
    window.draw(interiorSprite);
}