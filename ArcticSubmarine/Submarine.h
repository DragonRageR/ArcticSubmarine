#ifndef SUBMARINE_H
#define SUBMARINE_H

#include <string>
#include <iostream>
#include <SFML/Graphics.hpp> 

using namespace std;

class Submarine {
private:
    sf::Texture interiorTexture;
    sf::Sprite interiorSprite;

public:
    Submarine();

    void draw(sf::RenderWindow& window);
};

#endif