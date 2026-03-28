#ifndef BOSSROBOT_HPP
#define BOSSROBOT_HPP

#include "Robot.hpp"

class BossRobot : public Robot
{
private:
    int rageLevel;

public:
    BossRobot(string name, int health, int energy, int level, int attackPower, int defense, int rageLevel)
        : Robot(name, health, energy, level, attackPower, defense), rageLevel(rageLevel)
    {
        cout << "BossRobot constructor called." << endl;
    }

    ~BossRobot()
    {
        cout << "BossRobot destructor called." << endl;
    }

    void attack(Robot& target) override
    {
        int damage = getAttackPower() + rageLevel;
        cout << getName() << " launched an overwhelming boss attack!" << endl;
        target.takeDamage(damage);
    }

    void useSkill(Robot& target) override
    {
        if (getEnergy() >= 30)
        {
            cout << getName() << " used Apocalypse Cannon!" << endl;
            target.takeDamage(getAttackPower() + rageLevel + 40);
            setEnergy(getEnergy() - 30);
        }
        else
        {
            cout << getName() << " does not have enough energy for Apocalypse Cannon!" << endl;
        }
    }

    void showInfo() const override
    {
        Robot::showInfo();
        cout << "Type: BossRobot" << endl;
        cout << "Rage Level: " << rageLevel << endl;
    }
};

#endif