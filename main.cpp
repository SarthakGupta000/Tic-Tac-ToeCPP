#include <iostream>
#include <string>
#include "utils.hpp"

int main() {
    int **board = newBoard();
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            board[y][x] = 0;
        }
    }
    // main game loop
    while (checkWin(board) == -2) {
        printBoard(board);
        int y, x;
        std::cin >> y >> x;
        board[y][x] = -1;
        if (checkWin(board) != -2) {
            break;
        }
        moveAI(board);
    }
    int temp = checkWin(board);
    if (temp == 1) {
        std::cout << std::endl << "You Lost!";
    }
    if (temp == -1) {
        std::cout << std::endl << "You Won!";
    }
    if (temp == 0) {
        std::cout << std::endl << "Nobody Won!";
    }
    delBoard(board);
}