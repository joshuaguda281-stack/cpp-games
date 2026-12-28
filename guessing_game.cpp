
#include <iostream>
#include <random>
#include <string>
#include <sstream>

using namespace std;

// Function 1: Generate a secret number
int generateSecretNumber() {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100);

    return dist(gen);
}

// Function 2: Display game introduction
void displayIntroduction() {
    cout << "============================\n";
    cout << "     NUMBER GUESSING GAME\n";
    cout << "============================\n";
    cout << "Guess a number between 1 and 100.\n";
    cout << "You have 7 attempts!\n\n";
}

// Function 3: Get and validate player input
int getPlayerGuess() {
    string input;
    int guess;
    char extra;

    while (true) {
        cout << "Enter your guess: ";

        if (!getline(cin, input)) {
            cout << "\nInput ended. Goodbye!\n";
            return -1;
        }

        stringstream ss(input);

        if (!(ss >> guess) || (ss >> extra)) {
            cout << "Invalid input! Enter a whole number.\n";
            continue;
        }

        if (guess < 1 || guess > 100) {
            cout << "Enter a number between 1 and 100.\n";
            continue;
        }

        return guess;
    }
}

// Function 4: Check the player's guess
bool checkGuess(int guess, int secret) {

    if (guess > secret) {
        cout << "Too high!\n";
        return false;
    }

    if (guess < secret) {
        cout << "Too low!\n";
        return false;
    }

    return true;
}

// Function 5: Run the game
void playGame() {

    int secret = generateSecretNumber();
    int attempts = 0;
    const int MAX_ATTEMPTS = 7;

    displayIntroduction();

    while (attempts < MAX_ATTEMPTS) {

        cout << "\nAttempt " << attempts + 1
             << "/" << MAX_ATTEMPTS << "\n";

        int guess = getPlayerGuess();

        if (guess == -1) {
            return;
        }

        attempts++;

        if (checkGuess(guess, secret)) {
            cout << "\nYOU WON!\n";
            cout << "Attempts used: " << attempts << "\n";
            return;
        }
    }

    cout << "\nGAME OVER!\n";
    cout << "Secret number: " << secret << "\n";
}

// Main function
int main() {

    playGame();

    return 0;
}
