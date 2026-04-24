#pragma once
#include <string>

struct DamageState {
    double aero        = 0.0;   // % — adds lap time
    double brakes      = 0.0;   // % — accelerates tyre wear
    double suspension  = 0.0;   // % — worsens tyre temps
    double gearbox     = 0.0;   // % — risk of retirement each lap
};
