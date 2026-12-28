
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
    bool criticalHit = generateDamage(1, 5) == 1;

    if (criticalHit) {
        damage *= 2;
        cout << "\nCRITICAL HIT! You dealt double damage!\n";
    }

    monsterHP -= damage;

    if (monsterHP < 0) {
        monsterHP = 0;
    }

    cout << "\nYou attacked the monster!\n";
    cout << "Damage dealt: " << damage << "\n";

    return monsterHP;
}

// Restore up to 20 health without exceeding the player's maximum
int playerHeal(int playerHP) {
    int healthBeforeHealing = playerHP;
    playerHP += 20;

    if (playerHP > 100) {
        playerHP = 100;
    }

    cout << "\nYou healed for " << playerHP - healthBeforeHealing << " health.\n";
    cout << "Player Health: " << playerHP << "\n";

    return playerHP;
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
        cout << "2. Heal (restore 20 health)\n";
        cout << "3. Inspect health\n";
        cout << "4. Exit game\n";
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
            playerHP = playerHeal(playerHP);

            if (isAlive(monsterHP)) {
                playerHP = monsterAttack(playerHP);
            }

        }
        else if (choice == 3) {
            displayHealth(playerHP, monsterHP);
        }
        else if (choice == 4) {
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
