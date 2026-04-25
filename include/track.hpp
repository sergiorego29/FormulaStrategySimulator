#ifndef TRACK_HPP
#define TRACK_HPP

#include <string>

class Track {
private:
    std::string name;
    int totalLaps;
    double abrasiveness;
    double ambientTemp;
    double baseLapTime;

public:
    Track();
    Track(std::string name, int totalLaps, double abrasiveness, double ambientTemp, double baseLapTime);

    std::string getName() const;
    int getTotalLaps() const;
    double getAbrasiveness() const;
    double getAmbientTemp() const;
    double getBaseLapTime() const;
    double calculateTrackTemp() const;
};

#endif
