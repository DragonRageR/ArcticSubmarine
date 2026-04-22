#include "GameUI.h"
#include <sstream>
#include <iostream>
#include <algorithm> // Для std::max



using namespace std;

GameUI::GameUI() :
    timeText(font),
    infoText(font),
    portMenuText(font) {

    // Завантаження шрифту
    if (!font.openFromFile("resources/pixel_font.ttf")) {
        cerr << "ERROR: Failed to load font in GameUI" << endl;
    }

    // Налаштування тексту часу
    timeText.setCharacterSize(24);
    timeText.setFillColor(sf::Color::White);
    timeText.setPosition({ 50.f, 50.f });

    // Налаштування інфо-тексту
    infoText.setFont(font);
    infoText.setCharacterSize(20);
    infoText.setOutlineColor(sf::Color::Black);
    infoText.setOutlineThickness(2.0f);

    // Налаштування меню порту
    portMenuText.setFont(font);
    portMenuText.setCharacterSize(30);
    portMenuText.setFillColor(sf::Color::Cyan);
    portMenuText.setOutlineColor(sf::Color::Black);
    portMenuText.setOutlineThickness(3.0f);
    portMenuText.setPosition({ 350.f, 200.f });

    darkness.setSize({ 1280.f, 720.f });
    darkness.setFillColor(sf::Color(0, 0, 10, 0));
}

void GameUI::updateTime(int day, float gameHours) {
    int h = (int)gameHours;
    int m = (int)((gameHours - h) * 60);

    stringstream ss;
    ss << "DAY " << day << " | " << (h < 10 ? "0" : "") << h << ":" << (m < 10 ? "0" : "") << m;
    timeText.setString(ss.str());
}

void GameUI::updateDarkness(float batteryLevel, bool isSleeping) {
    int batAlpha = (batteryLevel < 20.f) ? (int)((20.f - batteryLevel) / 20.f * 200) : 0;
    if (batteryLevel <= 0) batAlpha = 230;

    int slpAlpha = isSleeping ? 150 : 0;

    darkness.setFillColor(sf::Color(0, 0, 0, std::max(batAlpha, slpAlpha)));
}

void GameUI::drawPrompt(sf::RenderWindow& window, std::string text, sf::Vector2f position) {
    infoText.setFillColor(sf::Color::White);
    infoText.setPosition({ position.x - 40.f, position.y - 100.f });
    infoText.setString(text);
    window.draw(infoText);
}

void GameUI::draw(sf::RenderWindow& window, SubmarineSystems& sys,
    int menuIndex, int currentMenu,
    InteractableObject* target, InteractableObject& box) {

    window.draw(darkness);
    window.draw(timeText);

    if (currentMenu == 1) { // меню коробок
        sf::RectangleShape bg({ 320.f, 360.f });
        bg.setFillColor(sf::Color(0, 0, 0, 230));
        bg.setOutlineThickness(3.f);
        bg.setOutlineColor(sf::Color::White);

        bg.setPosition({ box.getPosition().x - 180.f, box.getPosition().y - 320.f });
        window.draw(bg);

        infoText.setPosition({ bg.getPosition().x + 20.f, bg.getPosition().y + 20.f });
        infoText.setFillColor(sf::Color::White);

        stringstream ss;
        ss << "--- BOX CONTENTS ---\n\n";

        if (menuIndex == 0) ss << "> "; else ss << "  "; ss << "Wrench: " << (sys.boxHasWrench ? "YES" : "--") << "\n";
        if (menuIndex == 1) ss << "> "; else ss << "  "; ss << "Oil Cans: " << sys.boxOil << "\n";
        if (menuIndex == 2) ss << "> "; else ss << "  "; ss << "Batteries: " << sys.boxBatteries << "\n";

        ss << "\n--------------------\n";
        ss << "IN POCKETS:\n";
        ss << "Wrench: " << (sys.hasWrench ? "YES" : "NO") << "\n";
        ss << "Oil:    " << sys.oilCanisters << "\n";
        ss << "Batts:  " << sys.batteryKits << "\n";

        ss << "\n[Arrows] Select\n[E] Take | [ESC] Close";
        infoText.setString(ss.str());
        window.draw(infoText);
    }

    else if (currentMenu == 2 && target != nullptr) { // меню ою'єктів
        sf::RectangleShape bg({ 360.f, 260.f });
        bg.setFillColor(sf::Color(0, 0, 0, 230));
        bg.setOutlineThickness(3.f);

        sf::Color borderColor = sf::Color::White;
        if ((sys.isOverheated || sys.isEngineBroken)) {
            borderColor = sf::Color::Red;
        }

        bool isEngine = (target->getPosition().x < 600.f);

        if (!isEngine) borderColor = sf::Color::Cyan;

        bg.setOutlineColor(borderColor);
        bg.setPosition({ target->getPosition().x - 180.f, target->getPosition().y - 320.f });
        window.draw(bg);

        infoText.setPosition({ bg.getPosition().x + 20.f, bg.getPosition().y + 20.f });
        stringstream ss;

        if (isEngine) {
            infoText.setFillColor(borderColor);
            ss << "--- ENGINE SYSTEMS ---\n\n";

            if (menuIndex % 3 == 0) ss << "> "; else ss << "  "; ss << (sys.isEngineOn ? "Turn OFF" : "Turn ON");
            if (sys.isEngineBroken) ss << " [BROKEN]"; else if (sys.isOverheated) ss << " [HOT]"; ss << "\n";

            if (menuIndex % 3 == 1) ss << "> "; else ss << "  "; ss << "Add Oil (Inv: " << sys.oilCanisters << ")\n";
            if (menuIndex % 3 == 2) ss << "> "; else ss << "  "; ss << "Repair (Wrench: " << (sys.hasWrench ? "Yes" : "No") << ")\n";

            ss << "\n--------------------\n";
            ss << "Fuel: " << (int)sys.fuel << "L\n";
            ss << "Oil:  " << (int)sys.oilLevel << "%\n";
            ss << "Temp: " << (int)sys.engineTemp << " C";
        }
        else { // Комп'ютер
            infoText.setFillColor(sf::Color::Cyan);
            ss << "--- NAVIGATION & POWER ---\n\n";

            if (menuIndex == 0) ss << "> "; else ss << "  "; ss << "Repair Battery (Inv: " << sys.batteryKits << ")\n";

            ss << "\n--------------------\n";
            if (sys.battery > 0.0f) {
                ss << "Charge:    " << (int)sys.battery << "% / " << (int)sys.batteryHealth << "%\n";
                ss << "Next Port: " << (int)sys.currentLegDistance << " km\n";
                ss << "To Arctic: " << (int)sys.globalDistance << " km";
            }
            else {
                ss << "Charge:    0%\n";
                ss << "STATUS:    [OFFLINE]\n";
                ss << "Nav Data Unavailable";
            }
        }
        infoText.setString(ss.str());
        window.draw(infoText);
    }
}

void GameUI::showPortMenu(sf::RenderWindow& window, SubmarineSystems& sys) {
    sf::RectangleShape overlay({ 1280.f, 720.f });
    overlay.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(overlay);

    stringstream ss;
    ss << "DOCKED AT PORT\n\nNEXT LEG: " << (int)sys.nextLegDistance << " km\n"
        << "To ARCTIC: " << (int)sys.globalDistance << " km\n\n"
        << "[SPACE] - Depart";

    portMenuText.setString(ss.str());
    window.draw(portMenuText);
}

void GameUI::showWinScreen(sf::RenderWindow& window) {
    sf::RectangleShape overlay({ 1280.f, 720.f });
    overlay.setFillColor(sf::Color(0, 0, 0, 200));
    window.draw(overlay);

    portMenuText.setString("MISSION ACCOMPLISHED!\n\nARCTIC BASE REACHED.\n\n[ESC] - Exit Game");
    portMenuText.setFillColor(sf::Color::Green);
    window.draw(portMenuText);
}