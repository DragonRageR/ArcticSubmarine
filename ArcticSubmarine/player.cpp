#include "Player.h"
#include <iostream>

Player::Player() : sprite(texture) {
    if (!texture.loadFromFile("resources/player.png")) {
        std::cerr << "Error loading player.png" << std::endl;
    }
    else {
        texture.generateMipmap();

        currentFrame = sf::IntRect({ 0, 0 }, { frameWidth, frameHeight });

        sprite.setTextureRect(currentFrame);

        sprite.setScale({ 1.2f, 1.2f });

        sprite.setOrigin({ (float)frameWidth / 2.f, (float)frameHeight / 2.f });
    }

    sprite.setPosition({ 400.f, 415.f });
    state = PlayerState::Idle;
    lastState = PlayerState::Idle;
}

void Player::toggleSleep(sf::Vector2f bedPosition) {
    isSleeping = !isSleeping;

    if (isSleeping) {
        state = PlayerState::Sleeping;
        // Віддзеркалення
        sprite.setScale({ 1.2f, 1.2f });
        // Піднімаю спрайт на ліжко. 
        sprite.setPosition({ bedPosition.x, bedPosition.y - 35.f });
    }
    else {
        state = PlayerState::Idle;
        // Поверта. на підлогу
        sprite.setPosition({ sprite.getPosition().x, floorLevel });
    }
}

void Player::update(float dt) {
    bool isMoving = false;
    PlayerState newState = PlayerState::Idle;

    sf::Vector2f pos = sprite.getPosition();

    if (isSleeping) {
        newState = PlayerState::Sleeping;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A)) {
            toggleSleep({ pos.x, pos.y});
		}
    }
    else {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D)) {
            if (pos.x < rightBound) {
                sprite.move({ speed * dt, 0.f });
                isMoving = true;
            }
            sprite.setScale({ 1.2f, 1.2f });
        }
        else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A)) {
            if (pos.x > leftBound) {
                sprite.move({ -speed * dt, 0.f });
                isMoving = true;
            }
            sprite.setScale({ -1.2f, 1.2f });
        }

        // Фіксація на підлозі
        if (sprite.getPosition().y != floorLevel) {
            sprite.setPosition({ sprite.getPosition().x, floorLevel });
        }

        if (isMoving) newState = PlayerState::Walking;
        else newState = PlayerState::Idle;
        }
    if (newState != lastState) {
            state = newState;
            lastState = newState;
            currentFrameIndex = 0;
    }
    

    int row = 0;
    if (state == PlayerState::Walking) { maxFrames = 4; row = 1; }
    else if (state == PlayerState::Sleeping) { maxFrames = 4; row = 2; }
    else { maxFrames = 2; row = 0; }

    float animationSpeed = (state == PlayerState::Sleeping) ? 0.5f : 0.15f; // Стандартна швидкість

    if (state == PlayerState::Idle) {
        animationSpeed = 0.3f;
    }
    else if (state == PlayerState::Walking) {
        animationSpeed = 0.15f;
    }
    else if (state == PlayerState::Sleeping) {
        animationSpeed = 0.5f;
    }

    if (animationTimer.getElapsedTime().asSeconds() > animationSpeed) {

        currentFrameIndex++;
        if (currentFrameIndex >= maxFrames) {
            currentFrameIndex = 0;
        }

        currentFrame.position.x = currentFrameIndex * frameWidth;
        currentFrame.position.y = row * frameHeight;
        currentFrame.size = { frameWidth, frameHeight };

        sprite.setTextureRect(currentFrame);
        animationTimer.restart();
    }
}

void Player::draw(sf::RenderWindow& window) {
    window.draw(sprite);
}