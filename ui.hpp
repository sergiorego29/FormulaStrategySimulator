#pragma once
#include <string>
#include <vector>
#include "race_car.hpp"
#include "track.hpp"

// ANSI color codes
namespace Color {
    inline const std::string RESET   = "\033[0m";
    inline const std::string BOLD    = "\033[1m";
    inline const std::string RED     = "\033[1;31m";
    inline const std::string GREEN   = "\033[1;32m";
    inline const std::string YELLOW  = "\033[1;33m";
    inline const std::string BLUE    = "\033[0;34m";
    inline const std::string MAGENTA = "\033[1;35m";
    inline const std::string CYAN    = "\033[1;36m";
    inline const std::string WHITE   = "\033[1;37m";
    inline const std::string GREY    = "\033[0;37m";
    inline const std::string GOLD    = "\033[1;33m";
    inline const std::string SILVER  = "\033[0;37m";
    inline const std::string BRONZE  = "\033[0;33m";
    inline const std::string DIM     = "\033[2m";
}

namespace UI {
    void printHeader();
    void printTrackMenu(const std::vector<std::pair<std::string, Track>>& tracks);
    void printRaceHeader(const std::string& trackName, int lap, int totalLaps, bool sc);
    void printStandings(const std::vector<const RaceCar*>& sorted, int playerIdx);
    void printPlayerStatus(const RaceCar& car);
    void printEventBanner(const std::string& msg, const std::string& color);
    void printPitMenu(const RaceCar& car);
    void printPodium(const std::vector<const RaceCar*>& sorted);
    void printRaceSummary(const std::vector<const RaceCar*>& sorted,
                          const std::string& trackName, int totalLaps);
    std::string healthBar(double pct, int width = 16);
    std::string tyreColor(int type);
    std::string tyreDot(int type);
    std::string formatTime(double seconds);
    std::string formatGap(double gap, bool leader);
}
