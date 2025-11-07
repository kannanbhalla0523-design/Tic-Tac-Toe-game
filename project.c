#include <stdio.h>

char board[3][3];   // 3x3 game board

// Function to initialize the board with numbers 1–9
void initializeBoard() {
    char num = '1';
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = num++;
        }
    }
}

// Function to display the current board
void displayBoard() {
    printf("\n");
    for (int i = 0; i < 3; i++) {
        printf(" %c | %c | %c ", board[i][0], board[i][1], board[i][2]);
        if (i < 2) printf("\n---|---|---\n");
    }
    printf("\n");
}

// Function to check if a player has won
char checkWinner() {
    // Check rows
    for (int i = 0; i < 3; i++)
        if (board[i][0] == board[i][1] && board[i][1] == board[i][2])
            return board[i][0];

    // Check columns
    for (int i = 0; i < 3; i++)
        if (board[0][i] == board[1][i] && board[1][i] == board[2][i])
            return board[0][i];

    // Check diagonals
    if (board[0][0] == board[1][1] && board[1][1] == board[2][2])
        return board[0][0];
    if (board[0][2] == board[1][1] && board[1][1] == board[2][0])
        return board[0][2];

    return ' '; // no winner yet
}

// Function to check if the board is full (draw)
int isFull() {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] != 'X' && board[i][j] != 'O')
                return 0;
    return 1;
}

// Function to make a move
int makeMove(char player, int position) {
    int row = (position - 1) / 3;
    int col = (position - 1) % 3;

    if (position < 1 || position > 9 || board[row][col] == 'X' || board[row][col] == 'O')
        return 0;  // invalid move

    board[row][col] = player;
    return 1;
}

int main() {
    int position;
    char player = 'X';
    char winner = ' ';

    initializeBoard();

    printf("=== TIC TAC TOE GAME ===\n");
    printf("Player 1: X\nPlayer 2: O\n");

    while (1) {
        displayBoard();
        printf("Player %c, enter position (1-9): ", player);
        scanf("%d", &position);

        if (!makeMove(player, position)) {
            printf("Invalid move! Try again.\n");
            continue;
        }

        winner = checkWinner();
        if (winner != ' ') {
            displayBoard();
            printf("\n🎉 Player %c wins!\n", winner);
            break;
        }

        if (isFull()) {
            displayBoard();
            printf("\n😐 It's a draw!\n");
            break;
        }

        // Switch player
        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}