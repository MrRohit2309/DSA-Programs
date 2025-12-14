// Aim: - Problem Statement: Develop a program to identify and efficiently store a sparse matrix using compact representation and perform basic operations like display and simple transpose.

#include <iostream>
#include <vector>

const int R = 4; // Rows
const int C = 5; // Columns

// Structure to represent a triplet
struct Triplet {
    int row;
    int col;
    int value;
};

// Function to convert a matrix to its triplet representation
std::vector<Triplet> convertToTriplet(const int matrix[R][C]) {
    std::vector<Triplet> triplets;
    int nonZeroCount = 0;

    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            if (matrix[i][j] != 0) {
                triplets.push_back({i, j, matrix[i][j]});
                nonZeroCount++;
            }
        }
    }
    // Add header at the beginning
    triplets.insert(triplets.begin(), {R, C, nonZeroCount});
    return triplets;
}

// Function to display the triplet representation
void displayTriplet(const std::vector<Triplet>& triplets) {
    if (triplets.empty()) {
        std::cout << "Matrix is empty." << std::endl;
        return;
    }

    std::cout << "Row\tCol\tValue\n";
    std::cout << "---\t---\t-----\n";
    std::cout << "(Header)\t" << triplets[0].row << "\t" << triplets[0].col << "\t" << triplets[0].value << std::endl;

    for (size_t i = 1; i < triplets.size(); ++i) {
        std::cout << " \t" << triplets[i].row << "\t" << triplets[i].col << "\t" << triplets[i].value << std::endl;
    }
}

// Function for simple transpose
std::vector<Triplet> simpleTranspose(const std::vector<Triplet>& original) {
    if (original.empty()) return {};

    std::vector<Triplet> transposed;
    
    // Create new header: swap rows and columns
    transposed.push_back({original[0].col, original[0].row, original[0].value});

    // Iterate through original triplets and swap row and column
    for (size_t i = 1; i < original.size(); ++i) {
        transposed.push_back({original[i].col, original[i].row, original[i].value});
    }

    return transposed;
}

int main() {
    int sparseMatrix[R][C] = {
        {0, 0, 0, 5, 0},
        {0, 8, 0, 0, 0},
        {0, 0, 0, 0, 0},
        {1, 0, 0, 0, 9}
    };

    std::cout << "Original Matrix (Sparse):\n";
    for (int i = 0; i < R; ++i) {
        for (int j = 0; j < C; ++j) {
            std::cout << sparseMatrix[i][j] << " ";
        }
        std::cout << std::endl;
    }

    // Convert to triplet form
    std::vector<Triplet> tripletForm = convertToTriplet(sparseMatrix);
    std::cout << "\nTriplet Representation:\n";
    displayTriplet(tripletForm);

    // Perform simple transpose
    std::vector<Triplet> simpleTransposed = simpleTranspose(tripletForm);
    std::cout << "\nSimple Transposed Triplet Representation:\n";
    displayTriplet(simpleTransposed);

    return 0;
}
