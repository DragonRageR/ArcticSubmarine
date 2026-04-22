#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include "SubmarineSystems.h"
#include "GameUI.h"

#include "Submarine.h"
#include "Player.h"
#include "InteractableObject.h"

enum class GameState { SAILING, DOCKED, WIN };

class Scene {
private:
    Submarine gameLevel;
    Player player;

    SubmarineSystems systems;
    GameUI ui;              
    InteractableObject engineObj;
    InteractableObject computerObj;
    InteractableObject bedObj;
    InteractableObject boxObj;
    InteractableObject generatorObj;

    GameState currentState = GameState::DOCKED;

    float gameHours = 8.0f;
    int dayCount = 1;

    // 0 = NONE, 1 = LOOTING_BOX, 2 = OBJECT_INTERACTION
    int currentMenu = 0;

    int menuIndex = 0;
    float eHoldTimer = 0.0f;

    // ¬каз≥вник на те, з ким ми говоримо
    InteractableObject* currentInteractionTarget = nullptr;

    void closeMenu();

public:
    Scene();
    void update(float dt);
    void render(sf::RenderWindow& window);

    void dockAtPort();
    void departFromPort();
};