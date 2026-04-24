#pragma once
#include <string>
#include <vector>

struct Driver {
    std::string name;
    std::string code;
    std::string nationality;
    std::string teamName;
    std::string teamColor;  // ANSI escape code
    int skill;              // 80-97
    int aggression;         // 1-10
    int number;
};

inline const std::vector<Driver> AI_DRIVERS = {
    {"V. Stormsen", "STO", "NED", "RedStrike",    "\033[1;31m", 97, 8,  1},
    {"L. Hartwell", "HAR", "GBR", "SilverArrow",  "\033[0;37m", 95, 6, 44},
    {"C. Lefort",   "LEF", "MON", "Scuderia",      "\033[1;31m", 94, 7, 16},
    {"F. Almeida",  "ALM", "ESP", "Aston",         "\033[0;32m", 94, 9, 14},
    {"L. Norbury",  "NOR", "GBR", "Papaya",        "\033[1;33m", 93, 6,  4},
    {"C. Santos",   "SAN", "ESP", "Papaya",        "\033[1;33m", 92, 5, 55},
    {"G. Reston",   "RES", "GBR", "SilverArrow",  "\033[0;37m", 91, 5, 63},
    {"O. Picard",   "PIC", "AUS", "Papaya",        "\033[1;33m", 91, 6, 81},
    {"S. Padilla",  "PAD", "MEX", "RedStrike",     "\033[1;31m", 89, 5, 11},
    {"P. Gaston",   "GAS", "FRA", "Alpine",        "\033[0;34m", 87, 7, 10},
    {"N. Halberg",  "HAL", "GER", "Haas",          "\033[1;37m", 86, 6, 27},
    {"V. Boden",    "BOD", "FIN", "Sauber",        "\033[0;32m", 86, 4, 77},
    {"E. Olsen",    "OLS", "FRA", "Alpine",        "\033[0;34m", 85, 5, 31},
    {"Y. Tanaka",   "TAN", "JPN", "VCARB",         "\033[0;36m", 85, 8, 22},
    {"L. Stone",    "STN", "CAN", "Aston",         "\033[0;32m", 82, 4, 18},
    {"Z. Guo",      "GUO", "CHN", "Sauber",        "\033[0;32m", 82, 4, 24},
    {"K. Madsen",   "MAD", "DEN", "Haas",          "\033[1;37m", 84, 9, 20},
    {"O. Bergman",  "BER", "GBR", "Scuderia",      "\033[1;31m", 83, 6, 87},
    {"J. Dawson",   "DAW", "AUS", "Alpine",        "\033[0;34m", 81, 7, 61},
};
