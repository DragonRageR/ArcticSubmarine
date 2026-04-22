#include "SubmarineSystems.h"
#include <algorithm> // для std::max

void SubmarineSystems::update(float dt, float timeMultiplier) {
    float simDt = dt * timeMultiplier;

    if (isEngineOn && fuel > 0) {
        float fuelRate = isGeneratorOn ? 3.0f : 1.0f; // навантаження vs без
        fuel -= fuelRate * simDt;
        oilLevel -= 0.08f * simDt;
        if (oilLevel < 0) oilLevel = 0;

        // Температура
        float targetTemp = WORKING_TEMP;
        if (isGeneratorOn) targetTemp += 150.0f;
        if (oilLevel < 20.0f) targetTemp += 400.0f;

        float diff = targetTemp - engineTemp;

        float speed = (diff > 0) ? TEMP_RISE_SPEED : TEMP_COOL_RATE;
        engineTemp += diff * speed * simDt;

        // Перегрів
        if (engineTemp >= MAX_SAFE_TEMP) {
            isOverheated = true;
            isEngineBroken = true;
            isEngineOn = false;
            isGeneratorOn = false;
        }

        // Рух (км/год)
        float distStep = 50.0f * (simDt / 30.0f);
        currentLegDistance -= distStep;
        globalDistance -= distStep;

        if (fuel <= 0) {
            fuel = 0; isEngineOn = false; isGeneratorOn = false;
        }
    }
    else {
        // Остигання
        isEngineOn = false;
		isGeneratorOn = false;
        engineTemp += (10.0f - engineTemp) * TEMP_COOL_RATE * simDt;

        float coolingSpeed = TEMP_COOL_RATE * 0.05f;

        engineTemp += (10.0f - engineTemp) * coolingSpeed * simDt;

        if (engineTemp < 10.0f) engineTemp = 10.0f;
        if (isOverheated && engineTemp < 300.0f) isOverheated = false;
    }

    // Електрика
    if (isGeneratorOn && !isEngineOn) isGeneratorOn = false;

    if (isGeneratorOn) {
        battery += 2.5f * simDt; // заряджання
        if (battery > batteryHealth) battery = batteryHealth;
    }

    battery -= 0.4f * simDt; // розряджання
    if (battery < 0) battery = 0;
}

void SubmarineSystems::addOil() {
    if (oilCanisters > 0 && oilLevel < 100.f) {
        oilLevel += 30.f;
        if (oilLevel > 100.f) oilLevel = 100.f;
        oilCanisters--;
    }
}

void SubmarineSystems::repairEngine() {
    if (isEngineBroken && hasWrench && !isOverheated) {
        isEngineBroken = false;
    }
}