#include <iostream>
#include <string>
#include <cmath>

using namespace std;

char board[3][3] = {{'1', '2', '3'}, {'4', '5', '6'}, {'7', '8', '9'}};
char current_marker;
int current_player;

// Function to clear the terminal screen, \033[H moves cursor to top left, \033[2J clears screen
void clearScreen() {
    cout << "\033[H\033[2J"; 
}

void drawBoard() {
    clearScreen();
    cout << "\n  === TIC-TAC-TOE ===\n" << endl;
    
    for (int i = 0; i < 3; i++) {
        cout << "      "; 
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == 'X') cout << "\033[31m" << board[i][j] << "\033[0m"; // Red X
            else if (board[i][j] == 'O') cout << "\033[32m" << board[i][j] << "\033[0m"; // Green O
            else cout << "\033[90m" << board[i][j] << "\033[0m"; // Grey numbers

            if (j < 2) cout << "  |  ";
        }
        if (i < 2) cout << "\n    -----+-----+-----\n";
    }
    cout << "\n\n";
}

bool placeMarker(int slot) {
    int row = (slot - 1) / 3;
    int col = (slot - 1) % 3;

    if (board[row][col] != 'X' && board[row][col] != 'O') {
        board[row][col] = current_marker;
        return true;
    }
    return false;
}

int checkWinner() {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2]) return current_player;
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i]) return current_player;
    }
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2]) return current_player;
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0]) return current_player;
    return 0;
}

int main() {
    current_player = 1;
    current_marker = 'X';
    int winner = 0;
    
    drawBoard();

    for (int i = 0; i < 9; i++) {
        int slot;
        while (true) {
        cout << " Player " << current_player << " (" << current_marker << "), choose a slot: ";
        cin >> slot;

        if (cin.fail()) {
        cin.clear(); 
        cin.ignore(10000, '\n'); 
        drawBoard();
        cout << " [!] Error: Please enter a NUMBER between 1 and 9.\n";
        continue;
    }

        if (slot < 1 || slot > 9 || !placeMarker(slot)) {
            cout << " Invalid move! Press Enter to try again.";
            cin.ignore();
            cin.get();
            i--;
            drawBoard();
            continue;
        }
        break;
        }

        drawBoard();
        winner = checkWinner();
        if (winner != 0) break;

        current_player = (current_player == 1) ? 2 : 1;
        current_marker = (current_marker == 'X') ? 'O' : 'X';
    } 

    if (winner != 0) cout << "  CONGRATULATIONS! Player " << winner << " wins!\n" << endl;
    else cout << "  It's a draw!\n" << endl;

    return 0;
}