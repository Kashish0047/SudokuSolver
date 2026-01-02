#include <iostream>
#include <vector>
#include <ctime>
#include <cstdlib>
using namespace std;

#define N 9


void printBoard(int board[N][N]) {
    for(int i = 0; i < N; i++){
        for(int j = 0; j < N; j++){
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}


bool isSafe(int board[N][N], int row, int col, int num){
    for(int x = 0; x < N; x++)
        if(board[row][x] == num || board[x][col] == num)
            return false;

    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for(int i = 0; i < 3; i++)
        for(int j = 0; j < 3; j++)
            if(board[i + startRow][j + startCol] == num)
                return false;

    return true;
}


bool solveSudoku(int board[N][N]){
    for(int row = 0; row < N; row++){
        for(int col = 0; col < N; col++){
            if(board[row][col] == 0){
                for(int num = 1; num <= 9; num++){
                    if(isSafe(board, row, col, num)){
                        board[row][col] = num;
                        if(solveSudoku(board)) return true;
                        board[row][col] = 0; // backtrack
                    }
                }
                return false;
            }
        }
    }
    return true;
}


void fillRandomCells(int board[N][N], int fillCount){
    srand(time(0));
    int count = 0;
    while(count < fillCount){
        int row = rand() % N;
        int col = rand() % N;
        int num = 1 + rand() % 9;

        if(board[row][col] == 0 && isSafe(board, row, col, num)){
            board[row][col] = num;
            count++;
        }
    }
}

int main(){
    int board[N][N] = {0};

    
    fillRandomCells(board, 20);

    cout << "Random Sudoku Puzzle:\n";
    printBoard(board);

    if(solveSudoku(board)){
        cout << "\nSolved Sudoku:\n";
        printBoard(board);
    } else {
        cout << "No solution exists!\n";
    }

    return 0;
}
