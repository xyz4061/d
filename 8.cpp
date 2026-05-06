#include <iostream>
using namespace std;

#define MAX 10

int board[MAX][MAX];
int n;

// Function to print the chessboard
void printBoard()
{
    cout << "\nSolution:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << board[i][j] << " ";
        }
        cout << endl;
    }
}

// Function to check if queen can be placed safely
bool isSafe(int row, int col)
{
    int i, j;

    // Check left side of current row
    for (i = 0; i < col; i++)
    {
        if (board[row][i])
            return false;
    }

    // Check upper diagonal on left side
    for (i = row, j = col; i >= 0 && j >= 0; i--, j--)
    {
        if (board[i][j])
            return false;
    }

    // Check lower diagonal on left side
    for (i = row, j = col; i < n && j >= 0; i++, j--)
    {
        if (board[i][j])
            return false;
    }

    return true;
}

// Recursive function to solve N-Queens problem
bool solveNQueens(int col)
{
    // All queens are placed
    if (col >= n)
    {
        return true;
    }

    // Try placing queen in all rows
    for (int i = 0; i < n; i++)
    {
        if (isSafe(i, col))
        {
            // Place queen
            board[i][col] = 1;

            // Recur for next column
            if (solveNQueens(col + 1))
            {
                return true;
            }

            // Backtrack
            board[i][col] = 0;
        }
    }

    return false;
}

int main()
{
    cout << "Enter number of queens: ";
    cin >> n;

    // Initialize board with 0
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            board[i][j] = 0;
        }
    }

    if (solveNQueens(0))
    {
        printBoard();
    }
    else
    {
        cout << "Solution does not exist.\n";
    }

    return 0;
}