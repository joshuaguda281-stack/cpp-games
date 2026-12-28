
#include <iostream>
#include <random>
#include <string>
#include <sstream>

using namespace std;

int main() {

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100);

    int secret = dist(gen);
    int guess;
    int attempts = 0;
    const int MAX_ATTEMPTS = 7;

    string input;

    cout << "============================\n";
    cout << "     NUMBER GUESSING GAME\n";
    cout << "============================\n";

    cout << "Guess a number between 1 and 100.\n";
    cout << "You have 7 attempts!\n";

    while (attempts < MAX_ATTEMPTS) {

        cout << "\nAttempt " << attempts + 1 << "/"
             << MAX_ATTEMPTS << ": ";

        getline(cin, input);

        if (!cin) {
            cout << "\nInput ended. Goodbye!\n";
            return 0;
        }

        stringstream ss(input);
        char extra;

        if (!(ss >> guess) || (ss >> extra)) {
            cout << "Invalid input! Enter a whole number.\n";
            continue;
        }

        if (guess < 1 || guess > 100) {
            cout << "Number must be between 1 and 100.\n";
            continue;
        }

        attempts++;

        if (guess > secret) {
            cout << "Too high! Try a smaller number.\n";
        }
        else if (guess < secret) {
            cout << "Too low! Try a bigger number.\n";
        }
        else {
            cout << "\nCONGRATULATIONS! YOU WON!\n";
            cout << "Secret number: " << secret << "\n";
            cout << "Attempts used: " << attempts << "\n";
            return 0;
        }
    }

    cout << "\nGAME OVER!\n";
    cout << "The secret number was: " << secret << "\n";

    return 0;
}
