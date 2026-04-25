#pragma once
#include "race_car.hpp"
#include "track.hpp"
#include <vector>
#include <string>
#include <map>

struct RaceEvent {
    int  lap;
    std::string message;
    std::string color;
};

class RaceManager {
public:
    static const std::map<std::string, Track> CALENDAR;

    RaceManager(const Track& track, const std::string& playerName, int playerSkill);

    // Returns false when race is finished or player retired
    bool runLap();

    // Player pit stop decision — called before runLap on that lap
    void playerPit(int tyreType);

    bool isRaceOver() const;
    int  getCurrentLap() const    { return currentLap; }
    int  getTotalLaps() const     { return track.getTotalLaps(); }
    bool safetyCarActive() const  { return safetyCar; }
    const RaceCar& getPlayer() const { return cars[playerIdx]; }

    // Sorted by race time (position order)
    std::vector<const RaceCar*> getSorted() const;

    const std::vector<RaceEvent>& getLastLapEvents() const { return lastLapEvents; }
    int getPlayerIdx() const { return playerIdx; }

private:
    Track  track;
    double trackTemp;
    std::vector<RaceCar> cars;
    int    currentLap;
    int    playerIdx;
    bool   safetyCar;
    int    safetyCarLapsLeft;
    int    safetyCarCount;
    bool   playerPitRequested;
    int    playerPitTyreChoice;
    std::vector<RaceEvent> lastLapEvents;

    void pushEvent(const std::string& msg, const std::string& color);
    void checkSafetyCar();
};
