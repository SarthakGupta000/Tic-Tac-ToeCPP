#include "utils.hpp"

int main() {
    int **board = newBoard();
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            board[y][x] = 0;
        }
    }
    board[0][0] = -1;
    printBoard(board);
    moveAI(board);
    printBoard(board);
    return 0;
}