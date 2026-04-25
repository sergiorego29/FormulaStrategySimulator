#pragma once
#include "driver.hpp"
#include "damage_model.hpp"
#include "tyre_model.hpp"
#include "power_unit.hpp"
#include <string>
#include <vector>

class RaceCar {
public:
    static constexpr double MAX_FUEL     = 110.0;
    static constexpr double FUEL_PER_LAP = 1.8;
    static constexpr double PIT_TIME     = 22.0;

    RaceCar(const Driver& drv, bool player = false);

    // Simulate one lap; returns lap time (9999 if retired/safety car handled externally)
    double simulateLap(double trackTemp, double abrasiveness, bool safetyCar, double baseLapTime = 90.0);

    // Perform a pit stop — refuel + change tyres (time cost already applied externally)
    void doPitStop(int tyreType, double fuelAmount);

    // AI decision helpers
    bool   aiShouldPit(int raceLap, int totalLaps) const;
    int    aiChooseTyre(int lapsRemaining) const;

    // Getters
    const Driver& getDriver()     const { return driver; }
    double getRaceTime()          const { return raceTime; }
    double getLastLapTime()       const { return lastLapTime; }
    double getFuelLevel()         const { return fuelLevel; }
    double getTyreHealth()        const { return tyres.getHealth(); }
    double getTyreTemp()          const { return tyres.getTemp(); }
    int    getTyreType()          const { return tyres.getType(); }
    std::string getTyreName()     const { return tyres.getName(); }
    double getEngineHealth()      const { return powerUnit.getHealth(); }
    double getEngineTemp()        const { return powerUnit.getTemp(); }
    double getBattery()           const { return powerUnit.getBattery(); }
    const DamageState& getDamage() const { return damage; }
    int    getPitStops()          const { return pitStops; }
    int    getPosition()          const { return position; }
    int    getCurrentLap()        const { return currentLap; }
    bool   isRetired()            const { return retired; }
    std::string getRetireReason() const { return retireReason; }
    bool   getIsPlayer()          const { return isPlayer; }
    void   setPosition(int pos)         { position = pos; }

private:
    Driver     driver;
    TyreModel  tyres;
    PowerUnit  powerUnit;
    DamageState damage;

    double fuelLevel;
    double raceTime;
    double lastLapTime;
    int    currentLap;
    int    position;
    int    pitStops;
    int    targetPitLap;
    bool   isPlayer;
    bool   retired;
    std::string retireReason;

    void applyIncidentDamage();
};
