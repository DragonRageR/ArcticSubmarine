#pragma once
#include <SFML/Graphics.hpp>
#include <iostream>

class InteractableObject {
private:
    sf::Texture texture;
    sf::Sprite sprite;
    sf::Sprite outlineSprite;
    bool isHovered = false;

    float vibrationIntensity = 0.0f;

    sf::Texture outlineTexture;

public:
    InteractableObject();

    void setup(std::string imagePath, sf::Vector2f position, float scale = 1.0f);
    void update(sf::Vector2f playerPos);
    void draw(sf::RenderWindow& window);
    void setVibration(float intensity) { vibrationIntensity = intensity; }

    bool canInteract() const { return isHovered; }
    sf::Vector2f getPosition() const { return sprite.getPosition(); }
};