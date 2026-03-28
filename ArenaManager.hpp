#ifndef ARENAMANAGER_HPP
#define ARENAMANAGER_HPP

#include "AssaultRobot.hpp"
#include "DefenderRobot.hpp"
#include "MedicRobot.hpp"
#include "StealthRobot.hpp"
#include "BossRobot.hpp"

class ArenaManager
{
private:
    Robot* robots[10];
    int count;

public:
    ArenaManager() : count(0)
    {
        for (int i = 0; i < 10; i++)
        {
            robots[i] = nullptr;
        }

        cout << "ArenaManager constructor called." << endl;
    }

    ~ArenaManager()
    {
        for (int i = 0; i < count; i++)
        {
            delete robots[i];
        }

        cout << "ArenaManager destructor called." << endl;
    }

    void addRobot(Robot* robot)
    {
        if (count < 10)
        {
            robots[count] = robot;
            count++;
            cout << robot->getName() << " was added to the arena." << endl;
        }
        else
        {
            cout << "Arena is full!" << endl;
        }
    }

    void listRobots() const
    {
        cout << "\n=== Robot List ===" << endl;

        for (int i = 0; i < count; i++)
        {
            cout << "Index: " << i << endl;
            robots[i]->showInfo();
        }
    }

    void startBattleRound()
    {
        if (count < 2)
        {
            cout << "There are not enough robots for battle." << endl;
            return;
        }

        cout << "\n=== Round 1 Started ===" << endl;

        for (int i = 0; i < count; i++)
        {
            if (!robots[i]->isAlive())
            {
                continue;
            }

            int nextIndex = (i + 1) % count;

            while (nextIndex != i && !robots[nextIndex]->isAlive())
            {
                nextIndex = (nextIndex + 1) % count;
            }

            if (nextIndex == i)
            {
                break;
            }

            Robot& attacker = *robots[i];
            Robot& target = *robots[nextIndex];

            attacker.attack(target);
        }
    }

    void startBattleUntilWinner()
    {
        if (count < 2)
        {
            cout << "There are not enough robots for battle." << endl;
            return;
        }

        int round = 1;

        while (aliveCount() > 1)
        {
            cout << "\n=== ROUND " << round << " ===" << endl;

            for (int i = 0; i < count; i++)
            {
                if (!robots[i]->isAlive())
                {
                    continue;
                }

                int nextIndex = (i + 1) % count;

                while (nextIndex != i && !robots[nextIndex]->isAlive())
                {
                    nextIndex = (nextIndex + 1) % count;
                }

                if (nextIndex == i)
                {
                    break;
                }

                Robot& attacker = *robots[i];
                Robot& target = *robots[nextIndex];

                attacker.attack(target);
            }

            round++;
        }

        Robot* winner = getWinner();

        if (winner != nullptr)
        {
            cout << "\nWinning robot: " << winner->getName() << endl;
        }
        else
        {
            cout << "\nNo winner found." << endl;
        }
    }

    void useSpecialSkill(int index)
    {
        if (index < 0 || index >= count)
        {
            cout << "Invalid index!" << endl;
            return;
        }

        if (!robots[index]->isAlive())
        {
            cout << "This robot has already been eliminated." << endl;
            return;
        }

        int nextIndex = (index + 1) % count;

        while (nextIndex != index && !robots[nextIndex]->isAlive())
        {
            nextIndex = (nextIndex + 1) % count;
        }

        Robot& target = *robots[nextIndex];
        robots[index]->useSkill(target);
    }

    void analyzeRobotType(int index)
    {
        if (index < 0 || index >= count)
        {
            cout << "Invalid index!" << endl;
            return;
        }

        Robot* r = robots[index];

        if (dynamic_cast<AssaultRobot*>(r) != nullptr)
        {
            cout << r->getName() << " is an AssaultRobot." << endl;
        }
        else if (dynamic_cast<DefenderRobot*>(r) != nullptr)
        {
            cout << r->getName() << " is a DefenderRobot." << endl;
        }
        else if (dynamic_cast<MedicRobot*>(r) != nullptr)
        {
            cout << r->getName() << " is a MedicRobot." << endl;
        }
        else if (dynamic_cast<StealthRobot*>(r) != nullptr)
        {
            cout << r->getName() << " is a StealthRobot." << endl;
        }
        else if (dynamic_cast<BossRobot*>(r) != nullptr)
        {
            cout << r->getName() << " is a BossRobot." << endl;
        }
        else
        {
            cout << "Robot type could not be identified." << endl;
        }
    }

    void tryMedicSpecialHeal(int index)
    {
        if (index < 0 || index >= count)
        {
            cout << "Invalid index!" << endl;
            return;
        }

        Robot* r = robots[index];
        MedicRobot* medic = dynamic_cast<MedicRobot*>(r);

        if (medic != nullptr)
        {
            medic->healSpecial();
        }
        else
        {
            cout << r->getName() << " is not a MedicRobot. healSpecial cannot be used." << endl;
        }
    }

    void showScoreWithStaticCast(int index)
    {
        if (index < 0 || index >= count)
        {
            cout << "Invalid index!" << endl;
            return;
        }

        double score = robots[index]->getHealth() * 0.6 + robots[index]->getAttackPower() * 1.4;
        int shortScore = static_cast<int>(score);

        cout << "Calculated score for " << robots[index]->getName() << ": " << score << endl;
        cout << "Score converted to int with static_cast: " << shortScore << endl;
    }

    Robot* getRobot(int index)
    {
        if (index >= 0 && index < count)
        {
            return robots[index];
        }
        return nullptr;
    }

    int getCount() const
    {
        return count;
    }

    int aliveCount() const
    {
        int alive = 0;

        for (int i = 0; i < count; i++)
        {
            if (robots[i]->isAlive())
            {
                alive++;
            }
        }

        return alive;
    }

    Robot* getWinner() const
    {
        for (int i = 0; i < count; i++)
        {
            if (robots[i]->isAlive())
            {
                return robots[i];
            }
        }

        return nullptr;
    }
};

#endif