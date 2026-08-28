/*
 * CodeAlpha_SudokuSolver
 * Task 3: Sudoku Solver
 *
 * Represents the Sudoku grid as a 9x9 2D array (0 = empty cell).
 * Uses a backtracking algorithm to fill empty cells with valid numbers,
 * checking row, column, and 3x3 subgrid constraints before placing a value.
 *
 * The user can either enter their own puzzle (row by row, 0 for blanks)
 * or solve a built-in sample puzzle.
 */

#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

const int SIZE = 9;

// Print the grid in a readable 9x9 format with subgrid separators
void printGrid(const vector<vector<int>> &grid) {
    for (int row = 0; row < SIZE; row++) {
        if (row % 3 == 0 && row != 0) {
            cout << "------+-------+------\n";
        }
        for (int col = 0; col < SIZE; col++) {
            if (col % 3 == 0 && col != 0) {
                cout << "| ";
            }
            if (grid[row][col] == 0) {
                cout << ". ";
            } else {
                cout << grid[row][col] << " ";
            }
        }
        cout << "\n";
    }
}

// Check whether it's valid to place `num` at grid[row][col]
bool isValid(const vector<vector<int>> &grid, int row, int col, int num) {
    // Check row
    for (int c = 0; c < SIZE; c++) {
        if (grid[row][c] == num) return false;
    }
    // Check column
    for (int r = 0; r < SIZE; r++) {
        if (grid[r][col] == num) return false;
    }
    // Check 3x3 subgrid
    int boxRowStart = (row / 3) * 3;
    int boxColStart = (col / 3) * 3;
    for (int r = boxRowStart; r < boxRowStart + 3; r++) {
        for (int c = boxColStart; c < boxColStart + 3; c++) {
            if (grid[r][c] == num) return false;
        }
    }
    return true;
}

// Find the next empty cell (value 0). Returns false if the grid is full.
bool findEmptyCell(const vector<vector<int>> &grid, int &row, int &col) {
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            if (grid[row][col] == 0) return true;
        }
    }
    return false;
}

// Recursive backtracking solver
bool solveSudoku(vector<vector<int>> &grid) {
    int row, col;
    if (!findEmptyCell(grid, row, col)) {
        return true; // no empty cells left -> solved
    }

    for (int num = 1; num <= 9; num++) {
        if (isValid(grid, row, col, num)) {
            grid[row][col] = num;

            if (solveSudoku(grid)) {
                return true;
            }

            grid[row][col] = 0; // backtrack
        }
    }
    return false; // triggers backtracking in the caller
}

// Validate that the initial puzzle itself doesn't already break the rules
bool isInitialGridValid(vector<vector<int>> &grid) {
    for (int r = 0; r < SIZE; r++) {
        for (int c = 0; c < SIZE; c++) {
            int val = grid[r][c];
            if (val == 0) continue;
            grid[r][c] = 0; // temporarily clear to test against the rest
            bool ok = isValid(grid, r, c, val);
            grid[r][c] = val; // restore
            if (!ok) return false;
        }
    }
    return true;
}

vector<vector<int>> getSamplePuzzle() {
    return {
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    };
}

vector<vector<int>> readCustomPuzzle() {
    vector<vector<int>> grid(SIZE, vector<int>(SIZE, 0));
    cout << "Enter the puzzle row by row (9 numbers per row, use 0 for empty cells):\n";
    for (int r = 0; r < SIZE; r++) {
        cout << "Row " << (r + 1) << ": ";
        for (int c = 0; c < SIZE; c++) {
            while (!(cin >> grid[r][c]) || grid[r][c] < 0 || grid[r][c] > 9) {
                cout << "Invalid value. Enter digits 0-9 only: ";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
    }
    return grid;
}

int main() {
    cout << "========================================\n";
    cout << "            SUDOKU SOLVER\n";
    cout << "========================================\n\n";

    cout << "Choose an option:\n";
    cout << "  1. Solve the built-in sample puzzle\n";
    cout << "  2. Enter my own puzzle\n";
    cout << "Enter choice: ";

    int choice;
    cin >> choice;

    vector<vector<int>> grid;
    if (choice == 2) {
        grid = readCustomPuzzle();
    } else {
        grid = getSamplePuzzle();
        cout << "\nUsing built-in sample puzzle.\n";
    }

    cout << "\nInitial Puzzle:\n";
    printGrid(grid);

    if (!isInitialGridValid(grid)) {
        cout << "\nThe puzzle you entered violates Sudoku rules "
             << "(duplicate values in a row, column, or box). Cannot solve.\n";
        return 1;
    }

    cout << "\nSolving...\n\n";
    if (solveSudoku(grid)) {
        cout << "Solved Puzzle:\n";
        printGrid(grid);
    } else {
        cout << "No solution exists for the given puzzle.\n";
    }

    return 0;
}
