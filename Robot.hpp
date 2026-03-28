#ifndef ROBOT_HPP
#define ROBOT_HPP

#include <iostream>
#include <string>
using namespace std;

class ArenaManager;

class Robot
{
    friend class ArenaManager;
    friend void compareCorePower(const Robot& r1, const Robot& r2);

private:
    string name;
    int health;
    int energy;
    int level;
    int attackPower;
    int defense;
    const int serialNumber;

    static int robotCount;
    static int nextSerialNumber;

public:
    Robot(string name, int health, int energy, int level, int attackPower, int defense)
        : name(name), health(health), energy(energy), level(level),
          attackPower(attackPower), defense(defense), serialNumber(nextSerialNumber++)
    {
        robotCount++;
        cout << "Robot constructor called: " << this->name << endl;
    }

    virtual ~Robot()
    {
        robotCount--;
        cout << "Robot destructor called: " << name << endl;
    }

    virtual void attack(Robot& target) = 0;
    virtual void useSkill(Robot& target) = 0;

    virtual void showInfo() const
    {
        cout << "------------" << endl;
        cout << "Robot name: " << name << endl;
        cout << "Health: " << health << endl;
        cout << "Energy: " << energy << endl;
        cout << "Level: " << level << endl;
        cout << "Attack Power: " << attackPower << endl;
        cout << "Defense: " << defense << endl;
        cout << "Serial Number: " << serialNumber << endl;
    }

    string getName() const
    {
        return name;
    }

    int getHealth() const
    {
        return health;
    }

    int getEnergy() const
    {
        return energy;
    }

    int getLevel() const
    {
        return level;
    }

    int getAttackPower() const
    {
        return attackPower;
    }

    int getDefense() const
    {
        return defense;
    }

    int getSerialNumber() const
    {
        return serialNumber;
    }

    static int getRobotCount()
    {
        return robotCount;
    }

    bool isAlive() const
    {
        return health > 0;
    }

    void takeDamage(int amount)
    {
        int reducedDamage = amount - defense;

        if (reducedDamage < 0)
        {
            reducedDamage = 0;
        }

        health -= reducedDamage;

        if (health < 0)
        {
            health = 0;
        }

        cout << name << " took " << reducedDamage
             << " damage. Remaining health: " << health << endl;
    }

    void heal(int amount)
    {
        if (amount < 0)
        {
            amount = 0;
        }

        health += amount;

        cout << name << " recovered " << amount
             << " health. New health: " << health << endl;
    }

    void setEnergy(int energy)
    {
        if (energy < 0)
        {
            this->energy = 0;
        }
        else
        {
            this->energy = energy;
        }
    }

    Robot& setLevel(int level)
    {
        if (level > 0)
        {
            this->level = level;
        }
        return *this;
    }

    Robot& setName(string name)
    {
        this->name = name;
        return *this;
    }
};

int Robot::robotCount = 0;
int Robot::nextSerialNumber = 1000;

 void compareCorePower(const Robot& r1, const Robot& r2)
{
    int power1 = r1.attackPower + r1.defense + r1.level;
    int power2 = r2.attackPower + r2.defense + r2.level;

    cout << "--- Secret Power Analysis ---" << endl;
    cout << r1.name << " power score: " << power1 << endl;
    cout << r2.name << " power score: " << power2 << endl;

    if (power1 > power2)
    {
        cout << r1.name << " looks stronger." << endl;
    }
    else if (power2 > power1)
    {
        cout << r2.name << " looks stronger." << endl;
    }
    else
    {
        cout << "The two robots have equal power." << endl;
    }
}

#endif