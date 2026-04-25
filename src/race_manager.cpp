#include "race_manager.hpp"
#include "ui.hpp"
#include <algorithm>
#include <cstdlib>
#include <iostream>

const std::map<std::string, Track> RaceManager::CALENDAR = {
    {"Australia",       Track("Albert Park",      58, 1.0, 25.0,  81.0)},
    {"China",           Track("Shanghai",          56, 1.6, 20.0,  99.0)},
    {"Japan",           Track("Suzuka",            53, 1.8, 18.0,  95.0)},
    {"Bahrain",         Track("Sakhir",            57, 1.7, 30.0,  94.0)},
    {"Saudi_Arabia",    Track("Jeddah",            50, 0.9, 28.0,  93.0)},
    {"Miami",           Track("Miami Gardens",     57, 1.1, 29.0,  92.0)},
    {"Canada",          Track("Montreal",          70, 1.0, 22.0,  76.0)},
    {"Monaco",          Track("Montecarlo",        78, 0.8, 25.0,  75.0)},
    {"Spain",           Track("Barcelona",         66, 1.7, 26.0,  78.5)},
    {"Austria",         Track("Spielberg",         71, 1.2, 20.0,  69.0)},
    {"Britain",         Track("Silverstone",       52, 1.8, 19.0,  90.0)},
    {"Belgium",         Track("Spa",               44, 1.6, 18.0, 106.0)},
    {"Hungary",         Track("Budapest",          70, 1.2, 28.0,  82.0)},
    {"Netherlands",     Track("Zandvoort",         72, 1.5, 18.0,  75.0)},
    {"Italy",           Track("Monza",             53, 1.1, 26.0,  83.0)},
    {"Azerbaijan",      Track("Baku",              51, 0.9, 24.0, 107.0)},
    {"Singapore",       Track("Marina Bay",        62, 1.0, 30.0,  96.0)},
    {"USA",             Track("Austin",            56, 1.6, 28.0,  99.0)},
    {"Mexico",          Track("Mexico City",       71, 0.9, 22.0,  80.0)},
    {"Brazil",          Track("Sao Paulo",         71, 1.3, 24.0,  74.0)},
    {"Las_Vegas",       Track("Las Vegas",         50, 0.9, 15.0,  96.0)},
    {"Qatar",           Track("Lusail",            57, 1.7, 28.0,  84.0)},
    {"Abu_Dhabi",       Track("Yas Marina",        58, 1.2, 26.0,  87.0)},
};

// ─────────────────────────────────────────────
RaceManager::RaceManager(const Track& t, const std::string& playerName, int playerSkill)
    : track(t)
    , currentLap(0)
    , safetyCar(false)
    , safetyCarLapsLeft(0)
    , safetyCarCount(0)
    , playerPitRequested(false)
    , playerPitTyreChoice(3)
{
    trackTemp = track.calculateTrackTemp();

    Driver playerDriver;
    playerDriver.name       = playerName;
    playerDriver.code       = "YOU";
    playerDriver.nationality = "---";
    playerDriver.teamName   = "Apex Racing";
    playerDriver.teamColor  = "\033[1;36m";
    playerDriver.skill      = playerSkill;
    playerDriver.aggression = 6;
    playerDriver.number     = 0;

    cars.emplace_back(playerDriver, /*player=*/true);
    playerIdx = 0;

    for (const Driver& d : AI_DRIVERS)
        cars.emplace_back(d, false);
}

// ─────────────────────────────────────────────
void RaceManager::pushEvent(const std::string& msg, const std::string& color) {
    lastLapEvents.push_back({currentLap, msg, color});
}

void RaceManager::checkSafetyCar() {
    if (safetyCar) {
        safetyCarLapsLeft--;
        if (safetyCarLapsLeft <= 0) {
            safetyCar = false;
            pushEvent("GREEN FLAG — Safety car has returned to the pits.", Color::GREEN);
        }
    } else {
        double prob = 0.06;
        if ((double)rand() / RAND_MAX < prob) {
            safetyCar = true;
            safetyCarLapsLeft = 3 + rand() % 3;
            safetyCarCount++;
            pushEvent("SAFETY CAR DEPLOYED! Incident on track.", Color::YELLOW);
        }
    }
}

// ─────────────────────────────────────────────
bool RaceManager::runLap() {
    if (isRaceOver()) return false;

    currentLap++;
    lastLapEvents.clear();

    checkSafetyCar();

    int totalLaps = track.getTotalLaps();
    double abr    = track.getAbrasiveness();
    double base   = track.getBaseLapTime();

    // ── Simulate all cars ────────────────────
    for (int i = 0; i < (int)cars.size(); i++) {
        RaceCar& car = cars[i];
        if (car.isRetired()) continue;

        bool pit = false;

        if (i == playerIdx) {
            if (playerPitRequested) {
                pit = true;
                playerPitRequested = false;
            }
        } else {
            pit = car.aiShouldPit(currentLap, totalLaps);
        }

        car.simulateLap(trackTemp, abr, safetyCar, base);

        if (car.isRetired()) {
            if (i == playerIdx)
                pushEvent("YOUR CAR HAS RETIRED: " + car.getRetireReason() + "!", Color::RED);
            else
                pushEvent(car.getDriver().name + " has RETIRED! (" + car.getRetireReason() + ")", Color::RED);
            continue;
        }

        // Pit stop after the lap
        if (pit) {
            int tyreChoice;
            double fuelNeeded = RaceCar::MAX_FUEL - car.getFuelLevel();
            if (i == playerIdx) {
                tyreChoice = playerPitTyreChoice;
            } else {
                tyreChoice = car.aiChooseTyre(totalLaps - currentLap);
            }
            car.doPitStop(tyreChoice, fuelNeeded);

            if (i == playerIdx)
                pushEvent("YOU pitted — fitted " + car.getTyreName() + " tyres.", Color::CYAN);
            else
                pushEvent(car.getDriver().name + " pits for " + car.getTyreName() + " tyres.", Color::GREY);
        }

        // Announce significant new aero damage (>30% and just crossed threshold)
        if (!car.isRetired() && car.getDamage().aero > 30.0 && (rand() % 8 == 0)) {
            pushEvent(car.getDriver().name + " has significant aero damage!", Color::YELLOW);
        }
    }

    auto sorted = getSorted();
    for (int p = 0; p < (int)sorted.size(); p++) {
        const_cast<RaceCar*>(sorted[p])->setPosition(p + 1);
    }

    return true;
}

// ─────────────────────────────────────────────
void RaceManager::playerPit(int tyreType) {
    playerPitRequested   = true;
    playerPitTyreChoice  = tyreType;
}

// ─────────────────────────────────────────────
bool RaceManager::isRaceOver() const {
    if (currentLap >= track.getTotalLaps()) return true;
    if (cars[playerIdx].isRetired())        return true;
    return false;
}

// ─────────────────────────────────────────────
std::vector<const RaceCar*> RaceManager::getSorted() const {
    std::vector<const RaceCar*> ptrs;
    ptrs.reserve(cars.size());
    for (const auto& c : cars) ptrs.push_back(&c);

    std::stable_sort(ptrs.begin(), ptrs.end(), [](const RaceCar* a, const RaceCar* b) {
        // Retired cars go last, sorted by last completed lap descending
        if (a->isRetired() != b->isRetired())
            return !a->isRetired();
        if (a->isRetired() && b->isRetired())
            return a->getCurrentLap() > b->getCurrentLap();
        return a->getRaceTime() < b->getRaceTime();
    });

    return ptrs;
}
