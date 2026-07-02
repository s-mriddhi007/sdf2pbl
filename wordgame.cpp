#include <iostream>
#include <vector>
#include <string>
#include <fstream>
using namespace std;

class WordQuest {
private:
    vector<string> words = {"dragon", "castle", "treasure", "sword", "wizard"};
    vector<string> hints = {
        "A mythical fire-breathing creature",
        "A royal building",
        "Something valuable hidden",
        "A sharp weapon",
        "A magical person"
    };

    int score;
    int level;
    int attempts;
    string currentWord;
    string guessedWord;

public:
    WordQuest() {
        score = 0;
        level = 0;
    }

    void displayMenu() {
        cout << "\n===== WORD QUEST =====\n";
        cout << "1. Start New Game\n";
        cout << "2. Resume Game\n";
        cout << "3. Show High Score\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
    }

    void startNewGame() {
        score = 0;
        level = 0;
        playGame();
    }

    void playGame() {
        while (level < words.size()) {
            attempts = 6;
            currentWord = words[level];
            guessedWord = string(currentWord.length(), '_');

            cout << "\n--- Level " << level + 1 << " ---\n";
            cout << "Hint: " << hints[level] << endl;

            while (attempts > 0 && guessedWord != currentWord) {
                cout << "\nWord: " << guessedWord;
                cout << "\nAttempts left: " << attempts;
                cout << "\nScore: " << score;

                char guess;
                cout << "\nEnter a letter: ";
                cin >> guess;

                bool found = false;

                for (int i = 0; i < currentWord.length(); i++) {
                    if (currentWord[i] == guess && guessedWord[i] == '_') {
                        guessedWord[i] = guess;
                        found = true;
                    }
                }

                if (found) {
                    cout << "Correct!\n";
                    score += 10;
                } else {
                    cout << "Wrong!\n";
                    attempts--;
                    score -= 2;
                }
            }

            if (guessedWord == currentWord) {
                cout << "\nYou guessed the word: " << currentWord << endl;
                cout << "Level Complete!\n";
                level++;
            } else {
                cout << "\nGame Over! The word was: " << currentWord << endl;
                break;
            }
        }

        cout << "\nFinal Score: " << score << endl;
        saveHighScore();
    }

    void saveHighScore() {
        int highScore = loadHighScore();
        if (score > highScore) {
            ofstream file("highscore.txt");
            file << score;
            file.close();
            cout << "New High Score!\n";
        }
    }

    int loadHighScore() {
        ifstream file("highscore.txt");
        int highScore = 0;
        if (file.is_open()) {
            file >> highScore;
            file.close();
        }
        return highScore;
    }

    void showHighScore() {
        cout << "\nHigh Score: " << loadHighScore() << endl;
    }
};

int main() {
    WordQuest game;
    int choice;

    while (true) {
        game.displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                game.startNewGame();
                break;
            case 2:
                cout << "Resume not implemented separately (continues current state).\n";
                game.playGame();
                break;
            case 3:
                game.showHighScore();
                break;
            case 4:
                cout << "Exiting game...\n";
                return 0;
            default:
                cout << "Invalid choice!\n";
        }
    }

    return 0;
}