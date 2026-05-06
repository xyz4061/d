//1 Write a program to implement matrix multiplication using Strassen's method.
// (Divide and Conquer). 


#include <iostream>
#include <vector>
using namespace std;

typedef vector<vector<int>> Matrix;

// Function to add two matrices
Matrix add(Matrix A, Matrix B, int size)
{
    Matrix result(size, vector<int>(size));

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            result[i][j] = A[i][j] + B[i][j];
        }
    }

    return result;
}

// Function to subtract two matrices
Matrix subtract(Matrix A, Matrix B, int size)
{
    Matrix result(size, vector<int>(size));

    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            result[i][j] = A[i][j] - B[i][j];
        }
    }

    return result;
}

// Strassen Multiplication Function
Matrix strassen(Matrix A, Matrix B, int size)
{
    Matrix result(size, vector<int>(size));

    // Base case
    if (size == 1)
    {
        result[0][0] = A[0][0] * B[0][0];
        return result;
    }

    int newSize = size / 2;

    Matrix A11(newSize, vector<int>(newSize));
    Matrix A12(newSize, vector<int>(newSize));
    Matrix A21(newSize, vector<int>(newSize));
    Matrix A22(newSize, vector<int>(newSize));

    Matrix B11(newSize, vector<int>(newSize));
    Matrix B12(newSize, vector<int>(newSize));
    Matrix B21(newSize, vector<int>(newSize));
    Matrix B22(newSize, vector<int>(newSize));

    // Dividing matrices into 4 submatrices
    for (int i = 0; i < newSize; i++)
    {
        for (int j = 0; j < newSize; j++)
        {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + newSize];
            A21[i][j] = A[i + newSize][j];
            A22[i][j] = A[i + newSize][j + newSize];

            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + newSize];
            B21[i][j] = B[i + newSize][j];
            B22[i][j] = B[i + newSize][j + newSize];
        }
    }

    // Calculating P1 to P7
    Matrix P1 = strassen(add(A11, A22, newSize),
                         add(B11, B22, newSize), newSize);

    Matrix P2 = strassen(add(A21, A22, newSize),
                         B11, newSize);

    Matrix P3 = strassen(A11,
                         subtract(B12, B22, newSize), newSize);

    Matrix P4 = strassen(A22,
                         subtract(B21, B11, newSize), newSize);

    Matrix P5 = strassen(add(A11, A12, newSize),
                         B22, newSize);

    Matrix P6 = strassen(subtract(A21, A11, newSize),
                         add(B11, B12, newSize), newSize);

    Matrix P7 = strassen(subtract(A12, A22, newSize),
                         add(B21, B22, newSize), newSize);

    // Calculating C11, C12, C21, C22
    Matrix C11 = add(subtract(add(P1, P4, newSize), P5, newSize), P7, newSize);

    Matrix C12 = add(P3, P5, newSize);

    Matrix C21 = add(P2, P4, newSize);

    Matrix C22 = add(subtract(add(P1, P3, newSize), P2, newSize), P6, newSize);

    // Combining results into a single matrix
    for (int i = 0; i < newSize; i++)
    {
        for (int j = 0; j < newSize; j++)
        {
            result[i][j] = C11[i][j];
            result[i][j + newSize] = C12[i][j];
            result[i + newSize][j] = C21[i][j];
            result[i + newSize][j + newSize] = C22[i][j];
        }
    }

    return result;
}

// Function to print matrix
void printMatrix(Matrix mat, int size)
{
    for (int i = 0; i < size; i++)
    {
        for (int j = 0; j < size; j++)
        {
            cout << mat[i][j] << " ";
        }
        cout << endl;
    }
}

int main()
{
    int n;

    cout << "Enter size of matrix (power of 2): ";
    cin >> n;

    Matrix A(n, vector<int>(n));
    Matrix B(n, vector<int>(n));

    cout << "Enter elements of Matrix A:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> A[i][j];
        }
    }

    cout << "Enter elements of Matrix B:\n";
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cin >> B[i][j];
        }
    }

    Matrix result = strassen(A, B, n);

    cout << "\nResultant Matrix:\n";
    printMatrix(result, n);

    return 0;
}