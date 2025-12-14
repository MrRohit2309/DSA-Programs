/* Aim: - Write a program to construct and verify a magic square of order 'n' (for both even & odd) such that all rows, columns, and diagonals sum to the same value.*/

#include <iostream>
using namespace std;

// Function to print the square
void printSquare(int n, int square[20][20]) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            cout << square[i][j] << "\t";
        cout << endl;
    }
}

// Function to check if magic square is valid
bool verifyMagicSquare(int n, int square[20][20]) {
    int sum = 0;
    for (int j = 0; j < n; j++) sum += square[0][j]; // sum of first row

    // Check rows
    for (int i = 1; i < n; i++) {
        int rowSum = 0;
        for (int j = 0; j < n; j++) rowSum += square[i][j];
        if (rowSum != sum) return false;
    }

    // Check columns
    for (int j = 0; j < n; j++) {
        int colSum = 0;
        for (int i = 0; i < n; i++) colSum += square[i][j];
        if (colSum != sum) return false;
    }

    // Check diagonals
    int diag1 = 0, diag2 = 0;
    for (int i = 0; i < n; i++) {
        diag1 += square[i][i];
        diag2 += square[i][n - i - 1];
    }
    if (diag1 != sum || diag2 != sum) return false;

    return true;
}

// Odd order magic square using Siamese method
void oddMagicSquare(int n, int square[20][20]) {
    int i = 0, j = n / 2;
    for (int num = 1; num <= n * n; num++) {
        square[i][j] = num;
        int newi = (i - 1 + n) % n;
        int newj = (j + 1) % n;
        if (square[newi][newj] != 0) i = (i + 1) % n;
        else { i = newi; j = newj; }
    }
}

// Doubly-even order magic square (4, 8, 12, ...)
void doublyEvenMagicSquare(int n, int square[20][20]) {
    int num = 1;
    // Fill numbers sequentially
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            square[i][j] = num++;
    
    // Change numbers at specific positions
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            if ((i % 4 == j % 4) || ((i % 4 + j % 4) == 3))
                square[i][j] = n * n + 1 - square[i][j];
}

int main() {
    int n;
    int square[20][20] = {0};

    cout << "Enter the order of magic square (n): ";
    cin >> n;

    if (n % 2 == 1) {
        oddMagicSquare(n, square);
    } else if (n % 4 == 0) {
        doublyEvenMagicSquare(n, square);
    } else {
        cout << "Single-even order magic square (like 6,10) is not supported in this simple program." << endl;
        return 0;
    }

    cout << "\nMagic Square of order " << n << ":\n";
    printSquare(n, square);

    if (verifyMagicSquare(n, square))
        cout << "\nVerified: It is a magic square!" << endl;
    else
        cout << "\nVerification failed: Not a magic square." << endl;

    return 0;
}