#ifndef TYRE_MODEL_HPP
#define TYRE_MODEL_HPP

#include <string>

class TyreModel {
private:
    double health;
    double temp;
    int type;
    std::string name;

public:
    TyreModel();
    TyreModel(int tyreType);

    void updateTemp(double trackTemp, double fuelLevel);
    void updateHealth(double abrasiveness);

    double getHealth() const;
    double getTemp() const;
    int getType() const;
    std::string getName() const;
};

#endif
