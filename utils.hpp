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