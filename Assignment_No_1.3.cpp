// Aim: - Problem Statement: Implement matrix multiplication and analyze its performance using row-major vs column-major order access patterns to understand how memory layout affects cache performance.

#include <iostream>
#include <vector>

const int N = 3; // Example matrix size

// Function to perform standard matrix multiplication (less cache-friendly)
void standardMatrixMultiply(const int A[N][N], const int B[N][N], int C[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < N; ++k) {
                // A[i][k] access is good (row-major)
                // B[k][j] access is bad (j is fixed, k changes, jumping across memory)
                C[i][j] += A[i][k] * B[k][j];
            }
        }
    }
}

// Function to transpose a matrix
void transpose(const int A[N][N], int A_T[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            A_T[j][i] = A[i][j];
        }
    }
}

// Function to perform optimized matrix multiplication (more cache-friendly)
void optimizedMatrixMultiply(const int A[N][N], const int B[N][N], int C[N][N]) {
    int B_T[N][N]; // Transposed B
    transpose(B, B_T);

    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            C[i][j] = 0;
            for (int k = 0; k < N; ++k) {
                // A[i][k] access is good
                // B_T[j][k] access is good (both are now row-major access)
                C[i][j] += A[i][k] * B_T[j][k];
            }
        }
    }
}

void printMatrix(const int mat[N][N]) {
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            std::cout << mat[i][j] << " ";
        }
        std::cout << std::endl;
    }
}

int main() {
    int A[N][N] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}};
    int B[N][N] = {{9, 8, 7}, {6, 5, 4}, {3, 2, 1}};
    int C_standard[N][N];
    int C_optimized[N][N];

    std::cout << "Matrix A:\n";
    printMatrix(A);
    std::cout << "\nMatrix B:\n";
    printMatrix(B);

    // Standard multiplication
    standardMatrixMultiply(A, B, C_standard);
    std::cout << "\nResult of Standard Multiplication:\n";
    printMatrix(C_standard);
    std::cout << "Reasoning: The inner loop for 'B' accesses memory in a non-contiguous way (jumping down a column), which is slow for cache.\n";

    // Optimized multiplication
    optimizedMatrixMultiply(A, B, C_optimized);
    std::cout << "\nResult of Optimized Multiplication:\n";
    printMatrix(C_optimized);
    std::cout << "Reasoning: By transposing 'B' first, the inner loop for 'B_T' accesses memory contiguously (along a row), which is much faster due to cache.\n";

    return 0;
}