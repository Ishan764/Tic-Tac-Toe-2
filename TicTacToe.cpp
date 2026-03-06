#include <iostream>
#include <string>
#include <cstdlib>   // For rand() and srand()
#include <ctime>     // For time()
using namespace std;

char space[3][3] = { {'1','2','3'}, {'4','5','6'}, {'7','8','9'} };
int row, column;
char Token = 'X';
string s1, s2;
bool Draw = false;
bool playWithComputer = false;

void drawBoard() {
    cout << "        |       |     \n";
    cout << "   " << space[0][0] << "    |" << space[0][1] << "      |" << space[0][2] << " \n";
    cout << "_______ |_______|_____\n";
    cout << "        |       |     \n";
    cout << "   " << space[1][0] << "    |" << space[1][1] << "      |" << space[1][2] << " \n";
    cout << "_______ |_______|_____\n";
    cout << "        |       |    \n";
    cout << "   " << space[2][0] << "    |" << space[2][1] << "      |" << space[2][2] << " \n";
    cout << "        |       |    \n";
}

void initializeGame() {
    cout << "Choose game mode:\n1. Player vs Player\n2. Player vs Computer\nEnter 1 or 2: ";
    int choice;
    cin >> choice;
    cin.ignore();  // Ignore newline character after entering choice

    if (choice == 1) {
        playWithComputer = false;
        cout << "Enter the 1st player's name: ";
        getline(cin, s1);
        cout << "Enter the 2nd player's name: ";
        getline(cin, s2);
        cout << s1 << " will play 1st turn (X)\n";
    } else {
        playWithComputer = true;
        cout << "Enter the player's name: ";
        getline(cin, s1);
        s2 = "Computer";
        cout << s1 << " will play 1st turn (X), and the Computer will play as 'O'.\n";
    }
    drawBoard();
}

void playerTurn(string player) {
    int digits;
    cout << player << " (" << Token << "), please enter your move (1-9): ";
    cin >> digits;

    switch (digits) {
        case 1: row = 0; column = 0; break;
        case 2: row = 0; column = 1; break;
        case 3: row = 0; column = 2; break;
        case 4: row = 1; column = 0; break;
        case 5: row = 1; column = 1; break;
        case 6: row = 1; column = 2; break;
        case 7: row = 2; column = 0; break;
        case 8: row = 2; column = 1; break;
        case 9: row = 2; column = 2; break;
        default: 
            cout << "Invalid input! Try again.\n";
            playerTurn(player);
            return;
    }

    if (space[row][column] != 'X' && space[row][column] != 'O') {
        space[row][column] = Token;
        Token = (Token == 'X') ? 'O' : 'X';
    } else {
        cout << "Slot already taken! Try again.\n";
        playerTurn(player);
    }

    drawBoard();
}

void computerTurn() {
    int digits;
    cout << "Computer (O) is making a move...\n";
    do {
        digits = rand() % 9 + 1;
        row = (digits - 1) / 3;
        column = (digits - 1) % 3;
    } while (space[row][column] == 'X' || space[row][column] == 'O');

    space[row][column] = 'O';
    Token = 'X';

    drawBoard();
}

bool checkWinner() {
    for (int i = 0; i < 3; i++) {
        if (space[i][0] == space[i][1] && space[i][1] == space[i][2]) return true; 
        if (space[0][i] == space[1][i] && space[1][i] == space[2][i]) return true;
    }
    if (space[0][0] == space[1][1] && space[1][1] == space[2][2]) return true;
    if (space[0][2] == space[1][1] && space[1][1] == space[2][0]) return true;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (space[i][j] != 'X' && space[i][j] != 'O') return false;
        }
    }
    Draw = true;
    return true;
}

int main() {
    srand(time(0)); // Seed the random number generator
    initializeGame();

    while (!checkWinner()) {
        if (Token == 'X') {
            playerTurn(s1);
        } else {
            if (playWithComputer) {
                computerTurn();
            } else {
                playerTurn(s2);
            }
        }
    }

    if (Draw) {
        cout << "It's a draw!\n";
    } else if (Token == 'O') {
        cout << s1 << " (X) is the winner! Congratulations!\n";
    } else {
        cout << s2 << " (O) is the winner! Better luck next time!\n";
    }

    return 0;
}