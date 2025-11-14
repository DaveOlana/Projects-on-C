#include <stdio.h>

void CreateBoard(char board[3][3]);
void DisplayBoard(char board[3][3]);
void MakeMove(char board[3][3], char player);
char CheckWin(char board[3][3]);
int IsBoardFull(char board[3][3]);

int main() {
    char board[3][3];
    CreateBoard(board);

    char player = 'X';

    while (1) {
        DisplayBoard(board);

        char winner = CheckWin(board);
        if (winner != ' ') {
            printf("Player %c wins!\n", winner);
            break;
        }

        if (IsBoardFull(board)) {
            printf("It's a tie!\n");
            break;
        }

        MakeMove(board, player);

        player = (player == 'X') ? 'O' : 'X';
    }

    return 0;
}

void CreateBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            board[i][j] = ' ';
        }
    }
}

void DisplayBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            printf(" %c ", board[i][j]);
            if (j < 2) printf("|");
        }
        printf("\n");
        if (i < 2) printf("---+---+---\n");
    }
}

void MakeMove(char board[3][3], char player) {
    int cell, row, col;

    while (1) {
        printf("Player %c, choose a cell (1-9): ", player);
        if (scanf("%d", &cell) != 1) {
            printf("Invalid input. Enter a number 1-9.\n");
            while (getchar() != '\n');
            continue;
        }

        if (cell < 1 || cell > 9) {
            printf("Number must be between 1 and 9.\n");
            continue;
        }

        row = (cell - 1) / 3;
        col = (cell - 1) % 3;

        if (board[row][col] != ' ') {
            printf("Cell already taken. Try again!\n");
            continue;
        }

        board[row][col] = player;
        break;
    }
}

char CheckWin(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2]) {
            return board[i][0];
        }
    }

    for (int j = 0; j < 3; j++) {
        if (board[0][j] != ' ' &&
            board[0][j] == board[1][j] &&
            board[1][j] == board[2][j]) {
            return board[0][j];
        }
    }

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2]) {
        return board[0][0];
    }

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0]) {
        return board[0][2];
    }

    return ' ';
}

int IsBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            if (board[i][j] == ' ') {
                return 0;
            }
        }
    }
    return 1;
}
