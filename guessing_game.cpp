
#include <iostream>
#include <random>
using namespace std;

int main() {

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dist(1, 100);

    constexpr int maxAttempts = 7;
    int totalScore = 0;
    char playAgain = 'y';

    cout << "========================\n";
    cout << "   NUMBER GUESSING GAME\n";
    cout << "========================\n";

    while (playAgain == 'y' || playAgain == 'Y') {
        int secret = dist(gen);
        bool won = false;

        cout << "\nGuess a number between 1 and 100! You have "
             << maxAttempts << " attempts.\n";

        for (int attempts = 1; attempts <= maxAttempts; attempts++) {
            int guess;
            cout << "\nAttempt " << attempts << "/" << maxAttempts
                 << " - Enter your guess: ";
            if (!(cin >> guess)) {
                cerr << "\nInvalid input. Exiting game.\n";
                return 1;
            }

            if (guess > secret) {
                cout << "Too high! Try again.\n";
            }
            else if (guess < secret) {
                cout << "Too low! Try again.\n";
            }
            else {
                int roundScore = 100 - (attempts - 1) * 10;
                totalScore += roundScore;
                cout << "\nCongratulations! You won!\n";
                cout << "Attempts: " << attempts << endl;
                cout << "Round score: " << roundScore << endl;
                won = true;
                break;
            }
        }

        if (!won) {
            cout << "\nGame Over! You ran out of attempts.\n";
            cout << "The number was " << secret << ".\n";
            cout << "Round score: 0\n";
        }

        cout << "Total score: " << totalScore << endl;
        cout << "\nWould you like to play again? (y/n): ";
        if (!(cin >> playAgain)) {
            cerr << "\nInvalid input. Exiting game.\n";
            return 1;
        }
    }

    cout << "\nThanks for playing!\n";

    return 0;
}
