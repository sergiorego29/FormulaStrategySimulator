#include "track.hpp"
#include <cstdlib>

Track::Track() : name("Unknown"), totalLaps(0), abrasiveness(1.0), ambientTemp(20.0), baseLapTime(90.0) {}

Track::Track(std::string n, int laps, double abr, double amb, double base)
    : name(n), totalLaps(laps), abrasiveness(abr), ambientTemp(amb), baseLapTime(base) {}

std::string Track::getName() const { return name; }
int Track::getTotalLaps() const { return totalLaps; }
double Track::getAbrasiveness() const { return abrasiveness; }
double Track::getAmbientTemp() const { return ambientTemp; }
double Track::getBaseLapTime() const { return baseLapTime; }

double Track::calculateTrackTemp() const {
    double variation = (rand() % 10) - 5;
    return (ambientTemp * 1.2) + 15.0 + variation;
}
