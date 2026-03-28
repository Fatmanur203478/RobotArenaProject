#ifndef DEFENDERROBOT_HPP
#define DEFENDERROBOT_HPP

#include "Robot.hpp"

class DefenderRobot : public Robot
{
private:
    int shieldValue;

public:
    DefenderRobot(string name, int health, int energy, int level, int attackPower, int defense, int shieldValue)
        : Robot(name, health, energy, level, attackPower, defense), shieldValue(shieldValue)
    {
        cout << "DefenderRobot constructor called." << endl;
    }

    ~DefenderRobot()
    {
        cout << "DefenderRobot destructor called." << endl;
    }

    void attack(Robot& target) override
    {
        cout << getName() << " launched a defender attack." << endl;
        target.takeDamage(getAttackPower());
    }

    void useSkill(Robot& target) override
    {
        if (getEnergy() >= 15)
        {
            cout << getName() << " used Iron Wall and healed itself!" << endl;
            heal(shieldValue);
            setEnergy(getEnergy() - 15);
        }
        else
        {
            cout << getName() << " does not have enough energy for the skill!" << endl;
        }
    }

    void showInfo() const override
    {
        Robot::showInfo();
        cout << "Type: DefenderRobot" << endl;
        cout << "Shield Value: " << shieldValue << endl;
    }
};

#endif