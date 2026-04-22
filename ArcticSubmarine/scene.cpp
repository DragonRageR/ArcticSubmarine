#include "Scene.h"
#include <iostream>
#include <algorithm> 
#include <iomanip>   
#include <sstream>   
#include <cstdlib> 
#include <ctime> 

using namespace std;

Scene::Scene() {
    engineObj.setup("resources/engine.png", sf::Vector2f(380.f, 374.f), 0.46f);
    computerObj.setup("resources/computer.png", sf::Vector2f(1100.f, 393.f), 0.465f);
    bedObj.setup("resources/bed.png", sf::Vector2f(180.f, 371.8f), 0.46f);
    boxObj.setup("resources/box.png", sf::Vector2f(900.f, 403.f), 0.46f);
    generatorObj.setup("resources/generator.png", sf::Vector2f(650.f, 401.f), 0.46f);

    dockAtPort();
}

void Scene::dockAtPort() {
    currentState = GameState::DOCKED;

    // Звертаємось до систем
    systems.isEngineOn = false;
    systems.isGeneratorOn = false;

    engineObj.setVibration(0.0f);
    generatorObj.setVibration(0.0f);

    float randomLeg = 300.0f + (rand() % 301);

    if (systems.globalDistance - randomLeg < 500.0f) { 
        randomLeg = systems.globalDistance;
    }
    systems.nextLegDistance = randomLeg;

    std::cout << "--- ARRIVED AT PORT ---" << endl;
}

void Scene::departFromPort() {
    systems.fuel = 2100.0f;

    systems.boxOil = rand() % 3;
    systems.boxBatteries = rand() % 2;

    if (!systems.hasWrench) systems.boxHasWrench = (rand() % 2 == 0);
    else systems.boxHasWrench = false;

    systems.currentLegDistance = systems.nextLegDistance;
    systems.maxLegDistance = systems.nextLegDistance;
    currentState = GameState::SAILING;

    std::cout << "--- DEPARTING! ---" << endl;
}

void Scene::closeMenu() {
    currentMenu = 0;
    menuIndex = 0;
    currentInteractionTarget = nullptr;
}


void Scene::update(float dt) {
    if (currentState == GameState::WIN) 
    {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape)) std::exit(0);
        return;
    }

    if (currentState == GameState::DOCKED) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space)) departFromPort();
        player.update(dt);
        return;
    }

    //Час
    float timeMultiplier = player.getIsSleeping() ? 25.0f : 1.0f;
    gameHours += (24.0f / 720.0f) * timeMultiplier * dt;
    if (gameHours >= 24.0f) {
        gameHours -= 24.0f; dayCount++;
        // Псуємо батарею
        systems.batteryHealth -= 5.0f;
        if (systems.batteryHealth < 20.0f) systems.batteryHealth = 20.0f;
    }

    systems.update(dt, timeMultiplier);

    // Перевірка прибуття
    if (systems.currentLegDistance <= 0) dockAtPort();
    if (systems.globalDistance <= 0) currentState = GameState::WIN;

    // Оновлення UI
    ui.updateDarkness(systems.battery, player.getIsSleeping());
    ui.updateTime(dayCount, gameHours);

    // Вібрація
    engineObj.setVibration(systems.isGeneratorOn ? 2.0f : (systems.isEngineOn ? 1.0f : 0.0f));
    generatorObj.setVibration(systems.isGeneratorOn ? 2.0f : 0.0f);

    // Оновлення позицій
    if (currentMenu == 0) player.update(dt); // 0 = NONE
    sf::Vector2f pPos = player.getPosition();
    engineObj.update(pPos); computerObj.update(pPos); bedObj.update(pPos); boxObj.update(pPos); generatorObj.update(pPos);


    // Керування
    if (eHoldTimer > 0.0f) eHoldTimer -= dt;

    if (currentMenu == 1) { // Коробкии
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape)) closeMenu();
        if (eHoldTimer <= 0.0f) {
            // Навігація
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Down)) { menuIndex++; eHoldTimer = 0.2f; }
            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Up)) { menuIndex--; eHoldTimer = 0.2f; }
            if (menuIndex > 2) menuIndex = 0; if (menuIndex < 0) menuIndex = 2;

            if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::E)) {
                eHoldTimer = 0.2f;
                if (menuIndex == 0) { if (systems.boxHasWrench) { systems.hasWrench = true; systems.boxHasWrench = false; } }
                else if (menuIndex == 1) { if (systems.boxOil > 0) { systems.oilCanisters++; systems.boxOil--; } }
                else if (menuIndex == 2) { if (systems.boxBatteries > 0) { systems.batteryKits++; systems.boxBatteries--; } }
            }
        }
        return;
    }

    // --- Меню TAB ---
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Tab)) {
        if (currentMenu == 0) { // NONE
            if (engineObj.canInteract()) currentInteractionTarget = &engineObj;
            else if (computerObj.canInteract()) currentInteractionTarget = &computerObj;

            if (currentInteractionTarget != nullptr) {
                currentMenu = 2; // OBJECT_INTERACTION
                menuIndex = 0;
            }
        }

        if (currentMenu == 2 && currentInteractionTarget != nullptr) {
            if (eHoldTimer <= 0.0f) {
                // Навігація...
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Down)) { menuIndex++; eHoldTimer = 0.2f; }
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Up)) { menuIndex--; eHoldTimer = 0.2f; }

                int maxItems = (currentInteractionTarget == &engineObj) ? 2 : 0;
                if (menuIndex > maxItems) menuIndex = 0; if (menuIndex < 0) menuIndex = maxItems;

                // Дія
                if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::E)) {
                    eHoldTimer = 0.3f;
                    if (currentInteractionTarget == &engineObj) {
                        if (menuIndex == 0) { // вкл двигун
                            if (systems.fuel > 0 && !systems.isOverheated && !systems.isEngineBroken)
                                systems.isEngineOn = !systems.isEngineOn;
                        }
                        else if (menuIndex == 1) { // Oil
                            systems.addOil();
                        }
                        else if (menuIndex == 2) { // Repair
                            if (systems.engineTemp < 40.0f) { 
                                systems.repairEngine(); 
                            }
                        }
                    }
                    else if (currentInteractionTarget == &computerObj) {
                        if (systems.batteryHealth <= 100.f && systems.batteryKits > 0) {
                            systems.batteryHealth = 100.f; systems.battery = 100.f; systems.batteryKits--;
                        }
                    }
                }
            }
        }
    }
    else {
        if (currentMenu == 2) closeMenu();
    }
    if (currentMenu == 0) {
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::E) && eHoldTimer <= 0.0f) {

            // Коробка
            if (boxObj.canInteract()) {
                currentMenu = 1; // Відкриваємо меню коробки
                menuIndex = 0;
                eHoldTimer = 0.2f;
            }
            // Ліжко
            else if (bedObj.canInteract()) {
                player.toggleSleep(bedObj.getPosition());
                eHoldTimer = 0.5f;
            }
            // Прокинутись
            else if (player.getIsSleeping()) {
                player.toggleSleep({ 0,0 });
                eHoldTimer = 0.5f;
            }
            // Генератор
            else if (generatorObj.canInteract()) {
                systems.isGeneratorOn = !systems.isGeneratorOn; // Перемикаємо в системах
                eHoldTimer = 0.3f;
            }
        }
    }
}

void Scene::render(sf::RenderWindow& window) {
    // Світ
    gameLevel.draw(window);
    bedObj.draw(window); 
    computerObj.draw(window); 
    engineObj.draw(window); 
    boxObj.draw(window); 
    generatorObj.draw(window);
    player.draw(window);

    // Інтерфейс
    if (currentState == GameState::DOCKED) {
        ui.showPortMenu(window, systems);
    }
    else if (currentState == GameState::WIN) {
        ui.showWinScreen(window);
    }
    else {
        // Спочатку малюємо меню
        ui.draw(window, systems, menuIndex, currentMenu, currentInteractionTarget, boxObj);

        // Якщо меню закрите (0) - показуємо підказки над об'єктами
        if (currentMenu == 0) {
            if (boxObj.canInteract()) 
                ui.drawPrompt(window, "[E] Open Box", boxObj.getPosition());
            
            else if (bedObj.canInteract()) 
                ui.drawPrompt(window, "[E] Sleep", bedObj.getPosition());
            
            else if (generatorObj.canInteract()) 
                ui.drawPrompt(window, systems.isGeneratorOn ? "[E] Stop Generator" : "[E] Start Generator", generatorObj.getPosition());
            
            else if (engineObj.canInteract() || computerObj.canInteract()) {
                // Визначаємо позицію для підказки
                sf::Vector2f pos = engineObj.canInteract() ? engineObj.getPosition() : computerObj.getPosition();
                ui.drawPrompt(window, "[Hold TAB] Menu", pos);
            }
        }
    }
}