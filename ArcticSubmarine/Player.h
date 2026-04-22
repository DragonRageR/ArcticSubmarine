#ifndef PLAYER_H
#define PLAYER_H

#include <SFML/Graphics.hpp>

enum class PlayerState {
    Idle,       // Стоїть (0-й рядок)
    Walking,    // Йде (1-й рядок)
    Sleeping    // Спить (2-й рядок)
};

class Player {
private:
    sf::Texture texture;
    sf::Sprite sprite;

    sf::Clock animationTimer;
    sf::IntRect currentFrame;

    int frameWidth = 128;
    int frameHeight = 128;

    int currentFrameIndex = 0; // Номер кадру
    int maxFrames = 4;     

    float speed = 180.0f; //(пікселів/кадр)

    PlayerState state;  
    PlayerState lastState; 

    float leftBound = 80.f;   // Ліва стіна
    float rightBound = 1200.f; // Права стіна
    float floorLevel = 415.f;

    bool isSleeping = false;

public:
    Player();

    void update(float dt);
    void draw(sf::RenderWindow& window);
    sf::Vector2f getPosition() const { return sprite.getPosition(); }

    void toggleSleep(sf::Vector2f bedPosition);
    bool getIsSleeping() const { return isSleeping; }
};

#endif