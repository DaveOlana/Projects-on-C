#include <stdio.h>
#include <ncurses.h>

// === Function Prototypes ===
void CreateBoard(char board[3][3]);
void DisplayBoard(WINDOW *win, char board[3][3], int cursorRow, int cursorCol);
void MakeMove(WINDOW *win, char board[3][3], char player);
char CheckWin(char board[3][3]);
int IsBoardFull(char board[3][3]);

// === MAIN FUNCTION ===
int main() {
    char board[3][3];
    CreateBoard(board);

    initscr();
    cbreak();
    noecho();
    curs_set(0);

    WINDOW *gamewin = newwin(15, 30, 1, 1);
    box(gamewin, 0, 0);
    keypad(gamewin, TRUE);  // ✅ Enable arrow keys for this window

    char player = 'X';
    while (1) {
        werase(gamewin);
        box(gamewin, 0, 0);
        mvwprintw(gamewin, 1, 10, "TIC TAC TOE");
        wrefresh(gamewin);

        DisplayBoard(gamewin, board, -1, -1);

        char winner = CheckWin(board);
        if (winner != ' ') {
            mvwprintw(gamewin, 13, 8, "Player %c wins!", winner);
            wrefresh(gamewin);
            wgetch(gamewin);
            break;
        }

        if (IsBoardFull(board)) {
            mvwprintw(gamewin, 13, 10, "It's a tie!");
            wrefresh(gamewin);
            wgetch(gamewin);
            break;
        }

        MakeMove(gamewin, board, player);
        player = (player == 'X') ? 'O' : 'X';
    }

    delwin(gamewin);
    endwin();
    return 0;
}

// === Create Empty Board ===
void CreateBoard(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            board[i][j] = ' ';
}

// === Display the Board ===
void DisplayBoard(WINDOW *win, char board[3][3], int cursorRow, int cursorCol) {
    int startY = 3, startX = 8;

    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            int y = startY + i * 2;
            int x = startX + j * 4;

            // Highlight the current cursor position
            if (i == cursorRow && j == cursorCol)
                wattron(win, A_REVERSE);

            mvwprintw(win, y, x, " %c ", board[i][j]);

            wattroff(win, A_REVERSE);
        }
    }

    // Draw grid lines
    mvwprintw(win, startY + 1, startX, "---+---+---");
    mvwprintw(win, startY + 3, startX, "---+---+---");
    wrefresh(win);
}

// === Handle Player Move ===
void MakeMove(WINDOW *win, char board[3][3], char player) {
    int row = 0, col = 0;
    int key;

    keypad(win, TRUE); // ✅ Ensure keypad active inside function too

    while (1) {
        DisplayBoard(win, board, row, col);
        key = wgetch(win);

        switch (key) {
            case KEY_UP:
                if (row > 0) row--;
                break;
            case KEY_DOWN:
                if (row < 2) row++;
                break;
            case KEY_LEFT:
                if (col > 0) col--;
                break;
            case KEY_RIGHT:
                if (col < 2) col++;
                break;
            case 10: // ENTER
                if (board[row][col] == ' ') {
                    board[row][col] = player;
                    return;
                }
                break;
            default:
                break;
        }
    }
}

// === Check for a Winner ===
char CheckWin(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        if (board[i][0] != ' ' &&
            board[i][0] == board[i][1] &&
            board[i][1] == board[i][2])
            return board[i][0];

    for (int j = 0; j < 3; j++)
        if (board[0][j] != ' ' &&
            board[0][j] == board[1][j] &&
            board[1][j] == board[2][j])
            return board[0][j];

    if (board[0][0] != ' ' &&
        board[0][0] == board[1][1] &&
        board[1][1] == board[2][2])
        return board[0][0];

    if (board[0][2] != ' ' &&
        board[0][2] == board[1][1] &&
        board[1][1] == board[2][0])
        return board[0][2];

    return ' ';
}

// === Check if Board is Full ===
int IsBoardFull(char board[3][3]) {
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (board[i][j] == ' ')
                return 0;
    return 1;
}
