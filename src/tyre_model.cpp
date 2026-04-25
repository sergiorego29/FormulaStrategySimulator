#include "tyre_model.hpp"

static const char* NAMES[] = {"", "C1-Hard", "C2-Med/Hard", "C3-Medium", "C4-Med/Soft", "C5-Soft"};
static const double K_THERMAL[] = {0, 0.15, 0.18, 0.20, 0.22, 0.25};
static const double WEAR_NORMAL[] = {0, 0.3, 0.5, 0.8, 1.2, 3.0};
static const double WEAR_HOT[]    = {0, 1.0, 1.5, 2.0, 3.0, 6.0};

TyreModel::TyreModel() : health(100.0), temp(30.0), type(3), name("C3-Medium") {}

TyreModel::TyreModel(int tyreType) : health(100.0), temp(30.0), type(tyreType) {
    name = (tyreType >= 1 && tyreType <= 5) ? NAMES[tyreType] : "Unknown";
}

void TyreModel::updateTemp(double trackTemp, double fuelLevel) {
    double target = trackTemp + 55.0 + (fuelLevel * 0.1);
    temp += (target - temp) * K_THERMAL[type];
}

void TyreModel::updateHealth(double abrasiveness) {
    double rate = (temp > 105.0) ? WEAR_HOT[type] : WEAR_NORMAL[type];
    health -= rate * abrasiveness;
    if (health < 0.0) health = 0.0;
}

double TyreModel::getHealth() const { return health; }
double TyreModel::getTemp()   const { return temp; }
int    TyreModel::getType()   const { return type; }
std::string TyreModel::getName() const { return name; }
