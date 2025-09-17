#include <iostream>
#include <cstdlib>  // for rand(), srand()
#include <ctime>    // for time()
using namespace std;

char board[3][3] = { {'1','2','3'},
                     {'4','5','6'},
                     {'7','8','9'} };

// function to draw the board
void drawBoard() {
    cout << "\n";
    cout << " " << board[0][0] << " | " << board[0][1] << " | " << board[0][2] << "\n";
    cout << "---+---+---\n";
    cout << " " << board[1][0] << " | " << board[1][1] << " | " << board[1][2] << "\n";
    cout << "---+---+---\n";
    cout << " " << board[2][0] << " | " << board[2][1] << " | " << board[2][2] << "\n";
    cout << "\n";
}

// function to check if someone won
char checkWinner() {
    // check rows
    for (int i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];
    }
    // check columns
    for (int i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];
    }
    // check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return ' '; // no winner yet
}

// function for computer move (random empty cell)
void computerMove() {
    int move, row, col;
    while (true) {
        move = rand() % 9 + 1; // pick 1-9
        row = (move - 1) / 3;
        col = (move - 1) % 3;
        if (board[row][col] != 'X' && board[row][col] != 'O') {
            board[row][col] = 'O'; // computer plays as O
            cout << "computer chose cell " << move << "\n";
            break;
        }
    }
}

int main() {
    srand(time(0)); // random number generator
    char player = 'X';  // user always starts
    int move;
    int movesCount = 0;

    while (true) {
        drawBoard();

        if (player == 'X') {
            // user turn
            cout << "your turn (choose 1-9): ";
            cin >> move;

            int row = (move - 1) / 3;
            int col = (move - 1) % 3;

            if (move < 1 || move > 9 || board[row][col] == 'X' || board[row][col] == 'O') {
                cout << "invalid move try again.\n";
                continue;
            }

            board[row][col] = 'X';
        } else {
            // computer turn
            computerMove();
        }

        movesCount++;

        // check winner
        char winner = checkWinner();
        if (winner == 'X' || winner == 'O') {
            drawBoard();
            if (winner == 'X')
                cout << "you win \n";
            else
                cout << "computer wins \n";
            break;
        }

        // check draw
        if (movesCount == 9) {
            drawBoard();
            cout << "it's a draw \n";
            break;
        }

        // switch turns
        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}
