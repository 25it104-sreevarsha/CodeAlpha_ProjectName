#include <iostream>
using namespace std;

const int SIZE = 9;

// Function to print the Sudoku grid
void printGrid(int grid[SIZE][SIZE]) {
    cout << "-------------------------\n";
    for (int row = 0; row < SIZE; row++) {
        for (int col = 0; col < SIZE; col++) {
            if (col % 3 == 0) cout << "| ";
            cout << grid[row][col] << " ";
        }
        cout << "|\n";
        if ((row + 1) % 3 == 0) cout << "-------------------------\n";
    }
}

// Function to check if placing num at grid[row][col] is valid
bool isSafe(int grid[SIZE][SIZE], int row, int col, int num) {
    // Check row
    for (int x = 0; x < SIZE; x++)
        if (grid[row][x] == num) return false;

    // Check column
    for (int x = 0; x < SIZE; x++)
        if (grid[x][col] == num) return false;

    // Check 3x3 subgrid
    int startRow = row - row % 3;
    int startCol = col - col % 3;
    for (int i = 0; i < 3; i++)
        for (int j = 0; j < 3; j++)
            if (grid[startRow + i][startCol + j] == num) return false;

    return true;
}

// Function to find an empty cell
bool findEmptyCell(int grid[SIZE][SIZE], int &row, int &col) {
    for (row = 0; row < SIZE; row++)
        for (col = 0; col < SIZE; col++)
            if (grid[row][col] == 0) return true;
    return false;
}

// Recursive backtracking solver
bool solveSudoku(int grid[SIZE][SIZE]) {
    int row, col;

    if (!findEmptyCell(grid, row, col)) return true; // Puzzle solved

    for (int num = 1; num <= 9; num++) {
        if (isSafe(grid, row, col, num)) {
            grid[row][col] = num; // Place number

            if (solveSudoku(grid)) return true;

            grid[row][col] = 0; // Backtrack
        }
    }

    return false; // Trigger backtracking
}

int main() {
    int grid[SIZE][SIZE];

    cout << "=== Interactive Sudoku Solver ===\n";
    cout << "Enter your Sudoku puzzle row by row.\n";
    cout << "Use 0 for empty cells.\n\n";

    for (int i = 0; i < SIZE; i++) {
        cout << "Enter 9 numbers for row " << i + 1 << " separated by spaces: ";
        for (int j = 0; j < SIZE; j++) {
            cin >> grid[i][j];
            if (grid[i][j] < 0 || grid[i][j] > 9) {
                cout << "Invalid input! Please enter numbers 0-9.\n";
                j--; // Repeat this input
            }
        }
    }

    cout << "\nOriginal Sudoku Puzzle:\n";
    printGrid(grid);

    if (solveSudoku(grid)) {
        cout << "\nSolved Sudoku Puzzle:\n";
        printGrid(grid);
    } else {
        cout << "\nNo solution exists for the given Sudoku.\n";
    }

    return 0;
}
