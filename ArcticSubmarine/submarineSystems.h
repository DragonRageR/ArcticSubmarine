#pragma once

class SubmarineSystems {
public:
    float fuel = 2100.0f;
    float battery = 100.0f;
    float batteryHealth = 100.0f;
    float engineTemp = 20.0f;
    float oilLevel = 100.0f;

    float globalDistance = 200.0f;
    float currentLegDistance = 500.0f;
    float nextLegDistance = 0.0f;
    float maxLegDistance = 500.0f;

    bool isEngineOn = false;
    bool isGeneratorOn = false;
    bool isOverheated = false;
    bool isEngineBroken = false;

    // Інвентар
    bool hasWrench = false;
    int oilCanisters = 0;
    int batteryKits = 0;

    int boxOil = 0; 	
    int boxBatteries = 0;
    bool boxHasWrench = false;

    const float WORKING_TEMP = 420.0f;
    const float MAX_SAFE_TEMP = 569.9f;

    const float TEMP_RISE_SPEED = 0.4f;
    const float TEMP_COOL_RATE = 0.1f;

    void update(float dt, float timeMultiplier);
    void chargeBattery(float amount);
    void repairEngine();
    void addOil();
};
