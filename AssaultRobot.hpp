#ifndef ASSAULTROBOT_HPP
#define ASSAULTROBOT_HPP

#include "Robot.hpp"

class AssaultRobot : public Robot
{
private:
    int criticalChance;

public:
    AssaultRobot(string name, int health, int energy, int level, int attackPower, int defense, int criticalChance)
        : Robot(name, health, energy, level, attackPower, defense), criticalChance(criticalChance)
    {
        cout << "AssaultRobot constructor called." << endl;
    }

    ~AssaultRobot()
    {
        cout << "AssaultRobot destructor called." << endl;
    }

    void attack(Robot& target) override
    {
        int damage = getAttackPower();

        if (criticalChance > 50)
        {
            damage += 20;
            cout << getName() << " critical hit!" << endl;
        }

        cout << getName() << " attacked!" << endl;
        target.takeDamage(damage);
    }

    void useSkill(Robot& target) override
    {
        if (getEnergy() >= 20)
        {
            cout << getName() << " used Overdrive Shot!" << endl;
            target.takeDamage(getAttackPower() + 30);
            setEnergy(getEnergy() - 20);
        }
        else
        {
            cout << getName() << " does not have enough energy!" << endl;
        }
    }

    void showInfo() const override
    {
        Robot::showInfo();
        cout << "Type: AssaultRobot" << endl;
        cout << "Critical Chance: " << criticalChance << endl;
    }
};

#endif