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
            if (board[y][x] == 1) {
                std::cout << "X";
            }
            else if (board[y][x] == -1) {
                std::cout << "O";
            }
            else {
                std::cout << "-";
            }
        }
        std::cout << std::endl;
    }
}

// returns -2 -1 0 1
// -2 for not leaf node
// -1 for user win
// 0 for draw
// 1 for ai win
int checkWin(int **board) {
    // horizontal
    int sum;
    for (int y = 0; y < 3; y++) {
        sum = 0;
        for (int x = 0; x < 3; x++) {
            if (board[y][x] == 1) {
                sum++;
            }
        }
        if (sum == 3) {
            return 1;
        }
    }
    for (int y = 0; y < 3; y++) {
        sum = 0;
        for (int x = 0; x < 3; x++) {
            if (board[y][x] == -1) {
                sum++;
            }
        }
        if (sum == 3) {
            return -1;
        }
    }
    // vertical
    for (int x = 0; x < 3; x++) {
        sum = 0;
        for (int y = 0; y < 3; y++) {
            if (board[y][x] == 1) {
                sum++;
            }
        }
        if (sum == 3) {
            return 1;
        }
    }
    for (int x = 0; x < 3; x++) {
        sum = 0;
        for (int y = 0; y < 3; y++) {
            if (board[y][x] == -1) {
                sum++;
            }
        }
        if (sum == 3) {
            return -1;
        }
    }
    // diagnol
    sum = 0;
    for (int i = 0; i < 3; i++) {
        if (board[i][i] == 1) {
            sum++;
        }
    }
    if (sum == 3) {
        return 1;
    }
    sum = 0;
    for (int i = 0; i < 3; i++) {
        if (board[i][i] == -1) {
            sum++;
        }
    }
    if (sum == 3) {
        return -1;
    }
    sum = 0;
    for (int i = 0; i < 3; i++) {
        if (board[i][2 - i] == 1) {
            sum++;
        }
    }
    if (sum == 3) {
        return 1;
    }
    sum = 0;
    for (int i = 0; i < 3; i++) {
        if (board[i][2 - i] == -1) {
            sum++;
        }
    }
    if (sum == 3) {
        return -1;
    }
    // final
    int count = 0;
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            if (board[y][x] == 0) {
                count++;
            }
        }
    }
    if (count == 0) {
        return 0;
    } else {
        return -2;
    }
}

// 1 shows ai has moved there
// -1 shows user has moved there
int minimax(int **board, int player) {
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

// ai is 1
// user is -1
void moveAI(int **board) {
    int temp;
    int eval[9];
    int pos[9][2];
    for (int y = 0; y < 9; y++) {
        for (int x = 0; x < 2; x++) {
            pos[y][x] = -1;
        }
    }
    for (int i = 0; i < 9; i++) {
        eval[i] = 1000;
    }
    int free1 = 0;
    for (int y = 0; y < 3; y++) {
        for (int x = 0; x < 3; x++) {
            if (board[y][x] == 0) {
                board[y][x] = 1; // ai tests move
                temp = minimax(board, -1); // change to -1 later if not working
                eval[free1] = temp;
                pos[free1][0] = y;
                pos[free1][1] = x;
                free1++;
                board[y][x] = 0;
            }
        }
    }
    int g = -1;
    for (int j = 0; j < free1; j++) {
        if (g == -1 || eval[j] > eval[g]) {
            g = j;
        }
    }
    if (g != -1) {
        board[pos[g][0]][pos[g][1]] = 1;
    }
}