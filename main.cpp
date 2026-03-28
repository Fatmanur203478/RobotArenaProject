#include "ArenaManager.hpp"

void inspectRobot(Robot* r)
{
    if (r != nullptr)
    {
        cout << "\n[Inspection with pointer]" << endl;
        r->showInfo();
    }
}

void repairRobot(Robot& r)
{
    cout << "\n[Repair with reference]" << endl;
    r.heal(15);
}

void showMenu()
{
    cout << "\n========= ROBOT ARENA MENU =========" << endl;
    cout << "1 - Add ready-made robots" << endl;
    cout << "2 - List robots" << endl;
    cout << "3 - Start 1 battle round" << endl;
    cout << "4 - Fight until there is a winner" << endl;
    cout << "5 - Use special skill" << endl;
    cout << "6 - Analyze robot type" << endl;
    cout << "7 - Try Medic special heal" << endl;
    cout << "8 - Show score with static_cast" << endl;
    cout << "9 - Pointer/reference test" << endl;
    cout << "10 - Show total robot count" << endl;
    cout << "0 - Exit" << endl;
    cout << "Choice: ";
}

int main()
{
    ArenaManager arena;
    int choice;

    do
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
        case 1:
            arena.addRobot(new AssaultRobot("Alpha", 100, 80, 1, 35, 10, 70));
            arena.addRobot(new DefenderRobot("Bravo", 130, 60, 1, 20, 20, 25));
            arena.addRobot(new MedicRobot("Charlie", 95, 90, 1, 18, 8, 30));
            arena.addRobot(new StealthRobot("Ghost", 90, 85, 1, 28, 6));
            arena.addRobot(new BossRobot("Titan", 180, 100, 3, 40, 15, 20));
            break;

        case 2:
            arena.listRobots();
            break;

        case 3:
            arena.startBattleRound();
            break;

        case 4:
            arena.startBattleUntilWinner();
            break;

        case 5:
        {
            int index;
            cout << "Enter robot index to use skill: ";
            cin >> index;
            arena.useSpecialSkill(index);
            break;
        }

        case 6:
        {
            int index;
            cout << "Enter robot index to analyze: ";
            cin >> index;
            arena.analyzeRobotType(index);
            break;
        }

        case 7:
        {
            int index;
            cout << "Enter robot index for Medic heal test: ";
            cin >> index;
            arena.tryMedicSpecialHeal(index);
            break;
        }

        case 8:
        {
            int index;
            cout << "Enter robot index to calculate score: ";
            cin >> index;
            arena.showScoreWithStaticCast(index);
            break;
        }

        case 9:
        {
            int index;
            cout << "Enter robot index for test: ";
            cin >> index;

            Robot* robotPtr = arena.getRobot(index);
            inspectRobot(robotPtr);

            if (robotPtr != nullptr)
            {
                Robot& robotRef = *robotPtr;
                repairRobot(robotRef);
            }
            break;
        }

        case 10:
            cout << "Total robot count: " << Robot::getRobotCount() << endl;
            break;

        case 0:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
