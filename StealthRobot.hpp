#ifndef STEALTHROBOT_HPP
#define STEALTHROBOT_HPP

#include "Robot.hpp"

class StealthRobot : public Robot
{
private:
    bool invisible;

public:
    StealthRobot(string name, int health, int energy, int level, int attackPower, int defense)
        : Robot(name, health, energy, level, attackPower, defense), invisible(false)
    {
        cout << "StealthRobot constructor called." << endl;
    }

    ~StealthRobot()
    {
        cout << "StealthRobot destructor called." << endl;
    }

    void attack(Robot& target) override
    {
        int damage = getAttackPower();

        if (invisible)
        {
            damage += 25;
            cout << getName() << " landed a critical hit in invisible mode!" << endl;
            invisible = false;
        }
        else
        {
            cout << getName() << " made a quick attack." << endl;
        }

        target.takeDamage(damage);
    }

    void useSkill(Robot& target) override
    {
        if (getEnergy() >= 15)
        {
            invisible = true;
            cout << getName() << " activated Shadow Mode! The next attack will be stronger." << endl;
            setEnergy(getEnergy() - 15);
        }
        else
        {
            cout << getName() << " does not have enough energy for Shadow Mode." << endl;
        }
    }

    void showInfo() const override
    {
        Robot::showInfo();
        cout << "Type: StealthRobot" << endl;
        cout << "Invisible: " << (invisible ? "Yes" : "No") << endl;
    }
};

#endif