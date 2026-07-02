#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <cstdio>
using namespace std;
class WordQuest {
private:
    bool gameStarted;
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
        gameStarted = false;

    }

    void displayMenu() {
        cout << "\033[33;45m\n=^..^= WORD QUEST =^..^=\033[0m\n";
        cout << "1. Start New Game\n";
        cout << "2. Resume Game\n";
        cout << "3. Show High Score\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";
    }

    void startNewGame() {
        score = 0;
        level = 0;
        gameStarted = true; 
        playGame();
    }

    void saveGame() {
    ofstream file("savegame.txt");

    file << score << endl;
    file << level << endl;
    file << attempts << endl;
    file << guessedWord << endl;

    file.close();
    }

    void resumeGame() 
    {
    ifstream file("savegame.txt");
    if (!file.is_open()) {
        cout << "\033[31mNo saved game found.\033[0m\n";
        return;
    }

    file>>score;
    file>>level;
    file>>attempts;
    file>>guessedWord;

    file.close();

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
                cout<< "\nWord: " <<guessedWord;
                cout<< "\nAttempts left: " <<attempts;
                cout<< "\nScore: " <<score;

                string input;
                cout << "\nEnter a letter: ";
                cin >> input;
                if (input.length() != 1 || !isalpha(input[0])) {
                    cout << "\033[31mInvalid input! Please enter a single letter. >_< \033[0m\n";
                    continue;
                }
                char guess = tolower(input[0]);

                bool found = false;

                for (int i = 0; i < currentWord.length(); i++) {
                    if (currentWord[i] == guess && guessedWord[i] == '_') {
                        guessedWord[i] = guess;
                        found = true;
                    }
                }

                if (found) {
                    cout << "\033[32m Correct :) \033[0m\n";
                    score += 10;
                } else {
                    cout << "\033[31m Wrong :( \033[0m\n";
                    attempts--;
                    score -= 2;
                }
                saveGame();
            }

            if (guessedWord == currentWord) {
                cout << "\nYou guessed the word: " << currentWord << endl;
                cout << "\033[32mLevel Complete!! ^_^ \033[0m \n";
                level++;
                guessedWord = "";
                saveGame();
            } else {
                cout << "\n\033[31m Game Over!! x_x \nThe word was: " << currentWord <<"\033[0m"<<endl;
                break;
            }
        }
        cout<<"\n";
        cout << "\033[33mFinal Score: " << score <<" \033[0m\n"<<endl;
        saveHighScore();
        remove("savegame.txt");
        gameStarted = false;
    }

    void saveHighScore() {
        int highScore = loadHighScore();
        if (score > highScore) {
            ofstream file("highscore.txt");
            file << score;
            file.close();
            cout << "\033[1;33m New High Score!!! \033[0m\n ";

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
        
        cout << "\n \033[1;33m High Score: " << loadHighScore() <<" \033[0m\n"<< endl;
        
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
                cout << "\033[33mResuming game...\033[0m\n";
                game.resumeGame();
                break;
            case 3:
                game.showHighScore();
                break;
            case 4:
                cout << "\033[33mExiting game...\033[0m\n";
                return 0;
            default:
                cout << "\033[31mInvalid choice! Try again!\033[0m\n";
        }
    }

    return 0;
}