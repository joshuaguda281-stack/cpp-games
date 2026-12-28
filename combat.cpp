
#include <iostream>
#include <random>

using namespace std;

// Random number generator
random_device rd;
mt19937 gen(rd());

// Generate random damage
int generateDamage(int minimum, int maximum) {
    uniform_int_distribution<> dist(minimum, maximum);
    return dist(gen);
}

// Display character health
void displayHealth(int playerHP, int monsterHP) {
    cout << "\n--- BATTLE STATUS ---\n";
    cout << "Player Health: " << playerHP << "\n";
    cout << "Monster Health: " << monsterHP << "\n";
}

// Player attacks monster
int playerAttack(int monsterHP) {

    int damage = generateDamage(10, 25);

    monsterHP -= damage;

    if (monsterHP < 0) {
        monsterHP = 0;
    }

    cout << "\nYou attacked the monster!\n";
    cout << "Damage dealt: " << damage << "\n";

    return monsterHP;
}

// Monster attacks player
int monsterAttack(int playerHP) {

    int damage = generateDamage(5, 20);

    playerHP -= damage;

    if (playerHP < 0) {
        playerHP = 0;
    }

    cout << "\nThe monster attacked you!\n";
    cout << "Damage received: " << damage << "\n";

    return playerHP;
}

// Check whether character is alive
bool isAlive(int health) {
    return health > 0;
}

// Main game
int main() {

    int playerHP = 100;
    int monsterHP = 80;

    cout << "========================\n";
    cout << "      MONSTER BATTLE\n";
    cout << "========================\n";

    while (isAlive(playerHP) && isAlive(monsterHP)) {

        displayHealth(playerHP, monsterHP);

        cout << "\n1. Attack\n";
        cout << "2. Exit game\n";
        cout << "Choose an action: ";

        int choice;

        if (!(cin >> choice)) {
            cout << "Invalid input. Exiting game.\n";
            return 0;
        }

        if (choice == 1) {

            monsterHP = playerAttack(monsterHP);

            if (isAlive(monsterHP)) {
                playerHP = monsterAttack(playerHP);
            }

        }
        else if (choice == 2) {
            cout << "You escaped the battle!\n";
            return 0;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    if (isAlive(playerHP)) {
        cout << "\nVICTORY! You defeated the monster!\n";
    }
    else {
        cout << "\nDEFEAT! The monster defeated you!\n";
    }

    return 0;
}
