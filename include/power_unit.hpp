#ifndef POWER_UNIT_HPP
#define POWER_UNIT_HPP

class PowerUnit {
    static constexpr double K_HEAT        = 10.0;
    static constexpr double K_DISSIPATION = 0.15;

private:
    double health;
    double temp;
    double battery;
    bool   boost;
    int    mode;

public:
    PowerUnit(double engineHealth = 100.0);

    bool drive(double trackTemp);
    void updateTemp(double trackTemp, int mode);
    void updateHealth();
    void pressEnergyButton();

    double getHealth() const;
    double getTemp()   const;
    double getBattery() const;
    bool   isBoostActive() const;
};

#endif
