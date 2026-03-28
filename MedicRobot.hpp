#ifndef MEDICROBOT_HPP
#define MEDICROBOT_HPP

#include "Robot.hpp"

class MedicRobot : public Robot
{
private:
    int repairPower;

public:
    MedicRobot(string name, int health, int energy, int level, int attackPower, int defense, int repairPower)
        : Robot(name, health, energy, level, attackPower, defense), repairPower(repairPower)
    {
        cout << "MedicRobot constructor called." << endl;
    }

    ~MedicRobot()
    {
        cout << "MedicRobot destructor called." << endl;
    }

    void attack(Robot& target) override
    {
        cout << getName() << " attacked with a medical laser!" << endl;
        target.takeDamage(getAttackPower());
    }

    void useSkill(Robot& target) override
    {
        if (getEnergy() >= 20)
        {
            cout << getName() << " used Nano Repair." << endl;
            heal(repairPower);
            setEnergy(getEnergy() - 20);
        }
        else
        {
            cout << getName() << " does not have enough energy for the skill!" << endl;
        }
    }

    void healSpecial()
    {
        cout << getName() << " performed extra repairs with healSpecial!" << endl;
        heal(repairPower + 15);
    }

    void showInfo() const override
    {
        Robot::showInfo();
        cout << "Type: MedicRobot" << endl;
        cout << "Repair Power: " << repairPower << endl;
    }
};

#endif