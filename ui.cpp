#include "ui.hpp"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>
#include <vector>
#include <map>

// ─────────────────────────────────────────────────────────────────────────────
std::string UI::healthBar(double pct, int width) {
    int filled = static_cast<int>(std::round(pct / 100.0 * width));
    filled = std::max(0, std::min(filled, width));
    std::string bar;
    std::string col;
    if (pct > 60.0)       col = Color::GREEN;
    else if (pct > 30.0)  col = Color::YELLOW;
    else                  col = Color::RED;
    bar += col;
    for (int i = 0; i < filled; i++) bar += "\xe2\x96\x88";   // █
    bar += Color::DIM;
    for (int i = filled; i < width; i++) bar += "\xe2\x96\x91"; // ░
    bar += Color::RESET;
    return bar;
}

std::string UI::tyreColor(int type) {
    switch (type) {
        case 1: return Color::WHITE;
        case 2: return "\033[0;33m";
        case 3: return Color::YELLOW;
        case 4: return "\033[0;31m";
        case 5: return Color::RED;
        default: return Color::RESET;
    }
}

std::string UI::tyreDot(int type) {
    static const char* labels[] = {"", "HARD", "MED/H", "MED", "MED/S", "SOFT"};
    std::string s = tyreColor(type);
    s += "\xe2\x97\x8f";   // ●
    s += (type >= 1 && type <= 5) ? labels[type] : "?";
    s += Color::RESET;
    return s;
}

std::string UI::formatTime(double seconds) {
    if (seconds >= 9000.0) return " DNF ";
    int    mins = static_cast<int>(seconds) / 60;
    double secs = seconds - mins * 60.0;
    std::ostringstream oss;
    oss << mins << ":" << std::setw(6) << std::setfill('0') << std::fixed
        << std::setprecision(3) << secs;
    return oss.str();
}

std::string UI::formatGap(double gap, bool leader) {
    if (leader) return "  LEADER ";
    std::ostringstream oss;
    oss << "+" << std::fixed << std::setprecision(3) << gap << "s";
    return oss.str();
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printHeader() {
    std::cout << "\n";
    std::cout << Color::RED << "  ╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "  ║           F1 Race Strategy Simulator                    ║\n";
    std::cout << "  ╚══════════════════════════════════════════════════════════╝\n" << Color::RESET;
    std::cout << Color::DIM << "         20 cars  ·  Damage  ·  Strategy  ·  Glory\n\n" << Color::RESET;
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printTrackMenu(const std::vector<std::pair<std::string, Track>>& tracks) {
    std::cout << Color::CYAN << "╔══════════════════════════════════════════════════════════╗\n";
    std::cout << "║                    SELECT A CIRCUIT                     ║\n";
    std::cout << "╚══════════════════════════════════════════════════════════╝\n" << Color::RESET;

    std::cout << Color::BOLD << std::left
              << "  " << std::setw(18) << "KEY"
              << std::setw(22) << "CIRCUIT"
              << std::setw(6)  << "LAPS"
              << std::setw(8)  << "BASE LAP"
              << "\n" << Color::RESET;
    std::cout << Color::DIM << "  " << std::string(54, '-') << "\n" << Color::RESET;

    for (const auto& [key, t] : tracks) {
        std::cout << "  " << Color::YELLOW << std::setw(18) << key << Color::RESET
                  << std::setw(22) << t.getName()
                  << std::setw(6)  << t.getTotalLaps()
                  << "  " << formatTime(t.getBaseLapTime()) << "\n";
    }
    std::cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printRaceHeader(const std::string& trackName, int lap, int totalLaps, bool sc) {
    std::cout << "\n" << Color::CYAN;
    std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
    std::ostringstream title;
    title << "  LAP " << lap << " / " << totalLaps << "  │  " << trackName;
    if (sc) title << "  │  ⚠ SAFETY CAR";
    std::string t = title.str();
    std::cout << "║" << std::left << std::setw(63) << t << "║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n"
              << Color::RESET;
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printStandings(const std::vector<const RaceCar*>& sorted, int /*playerIdx*/) {
    std::cout << Color::BOLD
              << "  POS  DRIVER              TEAM           TYRE     GAP          LAST LAP   STOPS\n"
              << Color::DIM << "  " << std::string(84, '-') << "\n" << Color::RESET;

    double leaderTime = sorted.empty() ? 0.0 : sorted[0]->getRaceTime();

    for (int i = 0; i < (int)sorted.size(); i++) {
        const RaceCar* c = sorted[i];
        int pos = i + 1;

        // Position color
        std::string posColor;
        if      (pos == 1) posColor = Color::GOLD;
        else if (pos == 2) posColor = Color::SILVER;
        else if (pos == 3) posColor = Color::BRONZE;
        else               posColor = Color::RESET;

        std::string marker = c->getIsPlayer() ? Color::CYAN + "★" + Color::RESET : " ";

        std::ostringstream line;

        // POS
        line << "  " << posColor << std::setw(3) << pos << Color::RESET << " ";

        // Driver name (with star for player)
        line << marker << " ";
        std::string dname = c->getDriver().name;
        if (c->isRetired()) dname += " [DNF]";
        line << c->getDriver().teamColor << std::left << std::setw(19) << dname << Color::RESET;

        // Team
        line << std::setw(15) << c->getDriver().teamName;

        // Tyre
        line << tyreDot(c->getTyreType()) << "  ";

        // Gap
        if (c->isRetired()) {
            line << Color::RED << std::setw(13) << "RETIRED" << Color::RESET;
        } else {
            double gap = c->getRaceTime() - leaderTime;
            line << Color::GREY << std::setw(13) << formatGap(gap, pos == 1) << Color::RESET;
        }

        // Last lap
        line << std::setw(10) << formatTime(c->getLastLapTime());

        // Pit stops
        line << "  " << c->getPitStops();

        std::cout << line.str() << "\n";

        // Show only top 10 + player if player is outside top 10
        if (i == 9) {
            bool playerShown = false;
            for (int j = 0; j <= 9; j++)
                if (sorted[j]->getIsPlayer()) { playerShown = true; break; }
            if (!playerShown) {
                std::cout << Color::DIM << "  ...\n" << Color::RESET;
                // Find player
                for (int j = 10; j < (int)sorted.size(); j++) {
                    if (sorted[j]->getIsPlayer()) {
                        // print player row
                        const RaceCar* p = sorted[j];
                        double gap = p->getRaceTime() - leaderTime;
                        std::cout << "  " << Color::CYAN << std::setw(3) << (j+1) << Color::RESET
                                  << " ★ " << Color::CYAN << std::left << std::setw(19)
                                  << p->getDriver().name << Color::RESET
                                  << std::setw(15) << p->getDriver().teamName
                                  << tyreDot(p->getTyreType()) << "  "
                                  << Color::GREY << std::setw(13) << formatGap(gap, false) << Color::RESET
                                  << std::setw(10) << formatTime(p->getLastLapTime())
                                  << "  " << p->getPitStops() << "\n";
                        break;
                    }
                }
            }
            break;
        }
    }
    std::cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printPlayerStatus(const RaceCar& car) {
    const DamageState& dmg = car.getDamage();
    std::cout << Color::CYAN << "  YOUR STATUS ─────────────────────────────────────────────────\n"
              << Color::RESET;

    // Fuel
    std::cout << "  Fuel:    " << healthBar(car.getFuelLevel() / RaceCar::MAX_FUEL * 100.0)
              << "  " << std::fixed << std::setprecision(1) << car.getFuelLevel()
              << " / " << RaceCar::MAX_FUEL << " L\n";

    // Tyres
    double tyreHealth = car.getTyreHealth();
    std::string tyreTempStr;
    if (car.getTyreTemp() > 115.0)      tyreTempStr = Color::RED;
    else if (car.getTyreTemp() > 100.0) tyreTempStr = Color::YELLOW;
    else                                tyreTempStr = Color::GREEN;
    tyreTempStr += std::to_string(static_cast<int>(car.getTyreTemp())) + "°C" + Color::RESET;

    std::cout << "  Tyres:   " << healthBar(tyreHealth) << "  "
              << std::fixed << std::setprecision(1) << tyreHealth << "% ["
              << tyreDot(car.getTyreType()) << "]  " << tyreTempStr << "\n";

    // Engine
    double engHealth = car.getEngineHealth();
    std::string engTempStr;
    if (car.getEngineTemp() > 108.0)     engTempStr = Color::RED;
    else if (car.getEngineTemp() > 95.0) engTempStr = Color::YELLOW;
    else                                 engTempStr = Color::GREEN;
    engTempStr += std::to_string(static_cast<int>(car.getEngineTemp())) + "°C" + Color::RESET;

    std::cout << "  Engine:  " << healthBar(engHealth) << "  "
              << std::fixed << std::setprecision(1) << engHealth << "%  "
              << engTempStr << "\n";

    // Battery
    std::cout << "  Battery: " << healthBar(car.getBattery()) << "  "
              << std::fixed << std::setprecision(0) << car.getBattery() << "%\n";

    // Damage summary
    auto dmgBar = [](double v, const std::string& label) {
        if (v < 0.1) return;
        std::string col = (v > 50.0) ? Color::RED : (v > 20.0 ? Color::YELLOW : Color::GREY);
        std::cout << "  " << col << "⚠  " << label << ": "
                  << std::fixed << std::setprecision(1) << v << "%" << Color::RESET << "\n";
    };
    dmgBar(dmg.aero,       "Aero Damage  ");
    dmgBar(dmg.brakes,     "Brake Damage ");
    dmgBar(dmg.suspension, "Suspension   ");
    if (dmg.gearbox > 0.0)
        std::cout << "  " << Color::RED << "⚠  Gearbox: "
                  << std::fixed << std::setprecision(1) << dmg.gearbox
                  << "% — RETIREMENT RISK!" << Color::RESET << "\n";

    std::cout << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printEventBanner(const std::string& msg, const std::string& color) {
    std::cout << color << "  ▶  " << msg << Color::RESET << "\n";
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printPitMenu(const RaceCar& /*car*/) {
    std::cout << Color::CYAN
              << "  ┌────────────────────────────────────────────────────────┐\n"
              << "  │  STRATEGY CALL — What are your orders?                │\n"
              << "  ├────────────────────────────────────────────────────────┤\n"
              << "  │  [1] CONTINUE racing                                   │\n"
              << "  │  [2] BOX this lap  (pit stop)                          │\n"
              << "  └────────────────────────────────────────────────────────┘\n"
              << Color::RESET;
}

void UI::printPodium(const std::vector<const RaceCar*>& /*sorted*/) {
}

// ─────────────────────────────────────────────────────────────────────────────
void UI::printRaceSummary(const std::vector<const RaceCar*>& sorted,
                          const std::string& trackName, int totalLaps) {
    std::cout << "\n" << Color::CYAN;
    std::cout << "╔══════════════════════════════════════════════════════════════╗\n";
    std::cout << "║                    RACE CLASSIFICATION                      ║\n";
    std::cout << "║  " << std::left << std::setw(61) << trackName << "║\n";
    std::cout << "╚══════════════════════════════════════════════════════════════╝\n"
              << Color::RESET;

    std::cout << Color::BOLD
              << "  POS  DRIVER              TEAM           STOPS  RACE TIME\n"
              << Color::DIM << "  " << std::string(65, '-') << "\n" << Color::RESET;

    double leaderTime = sorted.empty() ? 0.0 : sorted[0]->getRaceTime();

    for (int i = 0; i < (int)sorted.size(); i++) {
        const RaceCar* c = sorted[i];
        int pos = i + 1;

        std::string posColor;
        if      (pos == 1) posColor = Color::GOLD;
        else if (pos == 2) posColor = Color::SILVER;
        else if (pos == 3) posColor = Color::BRONZE;
        else               posColor = Color::RESET;

        std::string marker = c->getIsPlayer() ? Color::CYAN + "★" + Color::RESET + " " : "  ";
        std::string dname  = c->isRetired() ? c->getDriver().name + " [DNF]" : c->getDriver().name;

        std::cout << "  " << posColor << std::setw(3) << pos << Color::RESET
                  << marker << c->getDriver().teamColor << std::left << std::setw(19) << dname << Color::RESET
                  << std::setw(15) << c->getDriver().teamName
                  << std::setw(7)  << c->getPitStops();

        if (c->isRetired()) {
            std::cout << Color::RED << "RETIRED" << Color::RESET;
        } else {
            double gap = c->getRaceTime() - leaderTime;
            if (pos == 1)
                std::cout << formatTime(c->getRaceTime());
            else
                std::cout << "+" << std::fixed << std::setprecision(3) << gap << "s";
        }
        std::cout << "\n";
    }

    // Player specific result
    for (const RaceCar* c : sorted) {
        if (c->getIsPlayer()) {
            int p = c->getPosition();
            std::cout << "\n" << Color::CYAN << "  ─────────────────────────────────────────\n";
            std::cout << "  YOUR RESULT: P" << p;
            if      (p == 1) std::cout << "  RACE WINNER";
            else if (p <= 3) std::cout << "  PODIUM FINISH";
            else if (p <= 10) std::cout << "  POINTS FINISH";
            else              std::cout << "  Out of points";
            std::cout << "\n";
            std::cout << "  Pit stops: " << c->getPitStops()
                      << "  |  Total laps: " << totalLaps << "\n"
                      << Color::RESET;
            break;
        }
    }
    std::cout << "\n";
}
