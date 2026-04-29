#include <iostream>

int **newBoard() {
    int **board = new int*[3];
    for (int i = 0; i < 3; i++) {
        board[i] = new int[3];
    }
    return board;
}

void delBoard(int **board) {
    for (int i = 0; i < 3; i++) {
        delete[] board[i];
    }
    delete[] board;
}

void printBoard(int **board) {
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            std::cout << board[y][x] << " ";
        }
        std::cout << std::endl;
    }
}

// returns -2 -1 0 1
// -2 for not leaf node
// -1 for user win
// 0 for draw
// 1 for ai win
int checkWin(int board[3][3]);

// 1 shows ai has moved there
// -1 shows user has moved there
int minimax(int board[3][3], int player) {
    int win = checkWin(board);
    if (win > -2) {
        return win;
    }
    int count = 0;
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++){
            if (board[y][x] == 0) {
                count++;
            }
        }
    }
    int arr[count];
    int idx = 0;
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            if (board[y][x] == 0) {
                board[y][x] = player;
                arr[idx] = minimax(board, (player * -1));
                idx++;
                board[y][x] = 0;
            }
        }
    }
    int temp = 0;
    for (int i = 0; i < count; i++) {
        if (player == 1) {
            if (arr[i] > arr[temp]) {
                temp = i;
            }
        }
        if (player == -1) {
            if (arr[i] < arr[temp]) {
                temp = i;
            }
        }
    }
    return arr[temp];
}