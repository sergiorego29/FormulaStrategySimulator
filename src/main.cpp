#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
#include <limits>
#include <cstdlib>
#include <ctime>
#include <cctype>

#include "ui.hpp"
#include "race_manager.hpp"

// ── Case-insensitive track key lookup ───────────────────────────────────────
static std::string findTrackKey(const std::string& input) {
    std::string lower = input;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    for (const auto& [key, track] : RaceManager::CALENDAR) {
        std::string keyLower = key;
        std::transform(keyLower.begin(), keyLower.end(), keyLower.begin(), ::tolower);
        if (keyLower == lower) return key;
    }
    return "";
}

// ── Helper: flush invalid cin input ─────────────────────────────────────────
static void clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// ── Tyre selection menu (for pit stop) ──────────────────────────────────────
static int chooseTyreInteractive() {
    std::cout << Color::CYAN
              << "  ┌───────────────────────────────────────────────┐\n"
              << "  │  TYRE SELECTION                               │\n"
              << "  ├───────────────────────────────────────────────┤\n"
              << "  │  [1] " << UI::tyreDot(1) << Color::CYAN << "  C1-Hard       (long life, +1.2s) │\n"
              << "  │  [2] " << UI::tyreDot(2) << Color::CYAN << "  C2-Med/Hard   (balanced, +0.6s)  │\n"
              << "  │  [3] " << UI::tyreDot(3) << Color::CYAN << "  C3-Medium     (standard, ±0s)    │\n"
              << "  │  [4] " << UI::tyreDot(4) << Color::CYAN << "  C4-Med/Soft   (fast, -0.6s)      │\n"
              << "  │  [5] " << UI::tyreDot(5) << Color::CYAN << "  C5-Soft       (fastest, -1.2s)   │\n"
              << "  └───────────────────────────────────────────────┘\n"
              << Color::RESET;

    int choice = 3;
    std::cout << "  Tyre choice (1-5): ";
    while (!(std::cin >> choice) || choice < 1 || choice > 5) {
        clearCin();
        std::cout << "  Invalid. Enter 1-5: ";
    }
    clearCin();
    return choice;
}

// ── Ask player for strategy each lap ────────────────────────────────────────
static bool askPlayerStrategy(RaceManager& mgr) {
    const RaceCar& player = mgr.getPlayer();
    UI::printPlayerStatus(player);
    UI::printPitMenu(player);

    int choice = 1;
    std::cout << "  Your decision (1 or 2): ";
    while (!(std::cin >> choice) || (choice != 1 && choice != 2)) {
        clearCin();
        std::cout << "  Enter 1 or 2: ";
    }
    clearCin();

    if (choice == 2) {
        int tyreType = chooseTyreInteractive();
        mgr.playerPit(tyreType);
        UI::printEventBanner("You call the BOX. Preparing pit stop...", Color::CYAN);
        return true;
    }
    return false;
}

// ─────────────────────────────────────────────────────────────────────────────
int main() {
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    UI::printHeader();

    std::vector<std::pair<std::string, Track>> trackList(
        RaceManager::CALENDAR.begin(), RaceManager::CALENDAR.end());
    std::sort(trackList.begin(), trackList.end(),
              [](const auto& a, const auto& b){ return a.first < b.first; });

    UI::printTrackMenu(trackList);

    std::string trackKey;
    std::cout << Color::YELLOW << "  Enter track name: " << Color::RESET;
    while (true) {
        std::string raw;
        std::cin >> raw;
        trackKey = findTrackKey(raw);
        if (!trackKey.empty()) break;
        std::cout << "  Not found. Try again: ";
        clearCin();
    }
    clearCin();
    Track selectedTrack = RaceManager::CALENDAR.at(trackKey);

    std::cout << "\n  " << Color::GREEN << "✓ Selected: " << selectedTrack.getName() << Color::RESET << "\n";

    std::cout << "\n  Enter your driver name: ";
    std::string playerName;
    std::getline(std::cin, playerName);
    if (playerName.empty()) playerName = "Player";

    std::cout << "  Choose skill level  [1] Rookie(82)  [2] Pro(88)  [3] Elite(94): ";
    int skillChoice = 2;
    while (!(std::cin >> skillChoice) || skillChoice < 1 || skillChoice > 3) {
        clearCin();
        std::cout << "  Enter 1, 2 or 3: ";
    }
    clearCin();
    int playerSkill = (skillChoice == 1) ? 82 : (skillChoice == 3) ? 94 : 88;

    std::cout << "\n  " << Color::CYAN << "Starting race in 3... 2... 1... GO!\n" << Color::RESET;
    std::cout << Color::DIM << "  Tip: type 2 at strategy prompt to pit. Choose tyres wisely!\n\n" << Color::RESET;

    RaceManager mgr(selectedTrack, playerName, playerSkill);

    while (!mgr.isRaceOver()) {
        int lap   = mgr.getCurrentLap() + 1;
        int total = mgr.getTotalLaps();

        UI::printRaceHeader(selectedTrack.getName(), lap, total, mgr.safetyCarActive());

        auto sorted = mgr.getSorted();
        UI::printStandings(sorted, mgr.getPlayerIdx());

        if (!mgr.getPlayer().isRetired())
            askPlayerStrategy(mgr);

        mgr.runLap();

        for (const auto& ev : mgr.getLastLapEvents())
            UI::printEventBanner(ev.message, ev.color);
        if (!mgr.getLastLapEvents().empty()) std::cout << "\n";
    }

    auto finalSorted = mgr.getSorted();
    UI::printPodium(finalSorted);
    UI::printRaceSummary(finalSorted, selectedTrack.getName(), selectedTrack.getTotalLaps());

    return 0;
}
