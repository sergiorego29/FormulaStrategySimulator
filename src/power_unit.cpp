#include "power_unit.hpp"

PowerUnit::PowerUnit(double engineHealth)
    : health(engineHealth), temp(80.0), battery(100.0), boost(false), mode(0) {}

void PowerUnit::pressEnergyButton() { boost = !boost; }

void PowerUnit::updateTemp(double trackTemp, int m) {
    double heatInput = (m + 1) * K_HEAT;
    double cooling   = (temp - trackTemp) * K_DISSIPATION;
    temp += (heatInput - cooling) * 0.1;
}

void PowerUnit::updateHealth() {
    if      (temp <= 90.0)  health -= 0.08;
    else if (temp <= 105.0) health -= 0.15;
    else                    health -= 0.40;
    if (health < 0.0) health = 0.0;
}

bool PowerUnit::drive(double trackTemp) {
    if (boost) {
        if (battery > 0.0) {
            battery -= 25.0;
            mode = 1;
        } else {
            boost = false;
            mode = 0;
        }
    } else {
        if (battery >= 100.0) {
            boost = true;
            mode = 1;
        } else {
            battery += 20.0;
            if (battery > 100.0) battery = 100.0;
            mode = 0;
        }
    }
    updateTemp(trackTemp, mode);
    updateHealth();
    return health > 0.0;
}

double PowerUnit::getHealth()  const { return health; }
double PowerUnit::getTemp()    const { return temp; }
double PowerUnit::getBattery() const { return battery; }
bool   PowerUnit::isBoostActive() const { return boost; }
