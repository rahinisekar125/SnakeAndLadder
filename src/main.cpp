#include <iostream>
#include <map>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <thread>
#include <chrono>

using namespace std;

// Snake and ladder positions
map<int,int> snakes = {
    {99, 54}, {70, 55}, {52, 42}, {25, 2}
};

map<int,int> ladders = {
    {6, 25}, {11, 40}, {46, 90}, {60, 85}
};

// Dice roll with animation
int rollDice() {
    cout << "Rolling dice";
    for (int i = 0; i < 3; i++) {
        cout << ".";
        cout.flush();
        this_thread::sleep_for(chrono::milliseconds(400));
    }
    cout << endl;
    return (rand() % 6) + 1;
}

// Draw board with highlighted players
void drawBoard(int p1, int p2) {
    cout << "\n----------- GAME BOARD -----------\n";

    for (int i = 100; i >= 1; i--) {
        cout << "[";

        if (i == p1 && i == p2)
            cout << "<<P1/P2>>";
        else if (i == p1)
            cout << "<<P1>>";
        else if (i == p2)
            cout << "<<P2>>";
        else if (snakes.count(i))
            cout << "  S  ";
        else if (ladders.count(i))
            cout << "  L  ";
        else {
            if (i < 10) cout << "  " << i << "  ";
            else cout << " " << i << "  ";
        }

        cout << "] ";

        if ((i - 1) % 10 == 0)
            cout << "\n";
    }

    cout << "----------------------------------\n";
    cout << "Legend: <<P1>> Player1  <<P2>> Player2  S Snake  L Ladder\n";
}

// Save game
void saveGame(int p1, int p2, int turn, int turnCount) {
    ofstream file("savegame.txt");
    file << p1 << " " << p2 << " " << turn << " " << turnCount;
    file.close();
    cout << "Game saved successfully.\n";
}

// Load game
bool loadGame(int &p1, int &p2, int &turn, int &turnCount) {
    ifstream file("savegame.txt");
    if (!file)
        return false;

    file >> p1 >> p2 >> turn >> turnCount;
    file.close();
    cout << "Game loaded successfully.\n";
    return true;
}

// Main gameplay
void playGame(int p1, int p2, int turn, int turnCount) {

    while (p1 < 100 && p2 < 100) {
        drawBoard(p1, p2);

        cout << "\nTurn " << turnCount + 1 << endl;

        cout << (turn == 1 ? "Player 1" : "Player 2")
             << " - Press Enter to roll dice...";
        cin.get();

        int dice = rollDice();
        cout << "Dice: " << dice << endl;

        int &player = (turn == 1) ? p1 : p2;

        if (player + dice <= 100)
            player += dice;

        if (snakes.count(player)) {
            cout << "Snake! Moving down to " << snakes[player] << endl;
            player = snakes[player];
        }
        else if (ladders.count(player)) {
            cout << "Ladder! Moving up to " << ladders[player] << endl;
            player = ladders[player];
        }

        cout << (turn == 1 ? "Player 1" : "Player 2")
             << " position: " << player << endl;

        turnCount++;

        cout << "\nPress S to save, any other key to continue: ";
        char choice;
        cin >> choice;
        cin.ignore();

        if (choice == 'S' || choice == 's') {
            saveGame(p1, p2, turn, turnCount);
            return;
        }

        turn = (turn == 1) ? 2 : 1;
    }

    cout << "\n=================================\n";
    if (p1 == 100)
        cout << "PLAYER 1 WINS!\n";
    else
        cout << "PLAYER 2 WINS!\n";

    cout << "Total turns played: " << turnCount << endl;
    cout << "=================================\n";
}

int main() {
    srand(time(0));

    while (true) {
        int choice;
        cout << "\n====== SNAKE AND LADDER ======\n";
        cout << "1. New Game\n";
        cout << "2. Load Game\n";
        cout << "3. Exit\n";
        cout << "Choose: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            playGame(0, 0, 1, 0);
        }
        else if (choice == 2) {
            int p1, p2, turn, turnCount;
            if (loadGame(p1, p2, turn, turnCount))
                playGame(p1, p2, turn, turnCount);
            else
                cout << "No saved game found.\n";
        }
        else if (choice == 3) {
            cout << "Exiting game...\n";
            break;
        }
        else {
            cout << "Invalid choice.\n";
        }

        cout << "\nPlay again? (Y/N): ";
        char again;
        cin >> again;
        cin.ignore();

        if (again != 'Y' && again != 'y')
            break;
    }

    return 0;
}
