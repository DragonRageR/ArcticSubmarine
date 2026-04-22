#pragma once
#include <SFML/Graphics.hpp>
#include "SubmarineSystems.h"
#include "InteractableObject.h"
#include "submarineSystems.h"

class GameUI {
private:
    sf::Font font;
    sf::Text infoText;
    sf::Text portMenuText;
    sf::Text timeText;
    sf::RectangleShape darkness;

public:
    GameUI();

    void updateTime(int day, float gameHours);
    void updateDarkness(float batteryLevel, bool isSleeping);

    void draw(sf::RenderWindow& window, SubmarineSystems& sys,
        int menuIndex, int menuState, InteractableObject* target, InteractableObject& box);

    void showPortMenu(sf::RenderWindow& window, SubmarineSystems& sys);
    void showWinScreen(sf::RenderWindow& window);
    void drawPrompt(sf::RenderWindow& window, std::string text, sf::Vector2f position);
};