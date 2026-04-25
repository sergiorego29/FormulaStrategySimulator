#include "race_car.hpp"
#include <cstdlib>
#include <algorithm>

RaceCar::RaceCar(const Driver& drv, bool player)
    : driver(drv)
    , tyres(5)
    , powerUnit(100.0)
    , fuelLevel(MAX_FUEL)
    , raceTime(0.0)
    , lastLapTime(0.0)
    , currentLap(0)
    , position(1)
    , pitStops(0)
    , isPlayer(player)
    , retired(false)
{
    // spread AI pit windows so cars don't all stop on the same lap
    targetPitLap = 22 + (rand() % 12);
}

// ─────────────────────────────────────────────
void RaceCar::applyIncidentDamage() {
    int roll = rand() % 100;
    if (roll < 50) {
        damage.aero       = std::min(100.0, damage.aero       + 5.0  + (rand() % 20));
    } else if (roll < 75) {
        damage.brakes     = std::min(100.0, damage.brakes     + 8.0  + (rand() % 15));
    } else if (roll < 90) {
        damage.suspension = std::min(100.0, damage.suspension + 10.0 + (rand() % 20));
    } else {
        damage.gearbox    = std::min(100.0, damage.gearbox    + 15.0 + (rand() % 30));
    }
}

// ─────────────────────────────────────────────
double RaceCar::simulateLap(double trackTemp, double abrasiveness, bool safetyCar, double baseLapTime) {
    if (retired) return 9999.0;

    currentLap++;

    fuelLevel -= FUEL_PER_LAP;
    if (fuelLevel < 0.0) fuelLevel = 0.0;

    bool puOk = powerUnit.drive(trackTemp);

    // suspension damage raises the tyre temperature target
    double effectiveTrackTemp = trackTemp + damage.suspension * 0.1;
    tyres.updateTemp(effectiveTrackTemp, fuelLevel);

    // brake damage multiplies abrasion, accelerating wear
    double effectiveAbr = abrasiveness * (1.0 + damage.brakes * 0.01);
    tyres.updateHealth(effectiveAbr);

    if (!puOk) {
        retired = true; retireReason = "Power Unit Failure";
        return 9999.0;
    }
    if (fuelLevel <= 0.0) {
        retired = true; retireReason = "Out of Fuel";
        return 9999.0;
    }
    if (tyres.getHealth() <= 0.0) {
        retired = true; retireReason = "Tyre Failure";
        return 9999.0;
    }
    if (damage.gearbox > 60.0) {
        double risk = (damage.gearbox - 60.0) * 0.008;
        if ((double)rand() / RAND_MAX < risk) {
            retired = true; retireReason = "Gearbox Failure";
            return 9999.0;
        }
    }

    double lapTime = 0.0;

    if (safetyCar) {
        lapTime = baseLapTime + 40.0 + ((double)rand() / RAND_MAX - 0.5) * 2.0;
        lastLapTime = lapTime;
        raceTime   += lapTime;
        return lapTime;
    }

    lapTime = baseLapTime;

    // skill 80 → +0s, skill 97 → -0.85s
    lapTime -= (driver.skill - 80) * 0.05;

    switch (tyres.getType()) {
        case 1: lapTime += 1.2;  break;
        case 2: lapTime += 0.6;  break;
        case 3:                  break;
        case 4: lapTime -= 0.6;  break;
        case 5: lapTime -= 1.2;  break;
    }

    double wear = 100.0 - tyres.getHealth();
    lapTime += wear * 0.045;

    if (tyres.getTemp() > 110.0)
        lapTime += (tyres.getTemp() - 110.0) * 0.06;

    lapTime += fuelLevel * 0.014;

    if (powerUnit.isBoostActive()) lapTime -= 0.5;
    if (powerUnit.getTemp() > 105.0)
        lapTime += (powerUnit.getTemp() - 105.0) * 0.04;

    lapTime += damage.aero * 0.018;
    lapTime += ((double)rand() / RAND_MAX - 0.5) * 1.0;

    if (trackTemp < 25.0)       lapTime += 1.5;
    else if (trackTemp > 45.0)  lapTime += (trackTemp - 45.0) * 0.04;

    double incidentProb = 0.004 * (0.5 + driver.aggression * 0.1);
    if ((double)rand() / RAND_MAX < incidentProb)
        applyIncidentDamage();

    lastLapTime = lapTime;
    raceTime   += lapTime;
    return lapTime;
}

// ─────────────────────────────────────────────
void RaceCar::doPitStop(int tyreType, double fuelAmount) {
    tyres = TyreModel(tyreType);
    fuelLevel += fuelAmount;
    if (fuelLevel > MAX_FUEL) fuelLevel = MAX_FUEL;
    raceTime += PIT_TIME;
    lastLapTime += PIT_TIME;
    pitStops++;
    targetPitLap = currentLap + 20 + (rand() % 15);
}

// ─────────────────────────────────────────────
bool RaceCar::aiShouldPit(int raceLap, int totalLaps) const {
    if (retired) return false;
    int lapsLeft = totalLaps - raceLap;
    if (tyres.getHealth() < 18.0) return true;
    if (fuelLevel < FUEL_PER_LAP * 3) return true;
    if (raceLap >= targetPitLap && lapsLeft > 5) return true;
    return false;
}

int RaceCar::aiChooseTyre(int lapsRemaining) const {
    if (lapsRemaining > 30) return 1;  // Hard
    if (lapsRemaining > 18) return 3;  // Medium
    return 5;                           // Soft
}
