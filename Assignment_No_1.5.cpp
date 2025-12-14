// Aim: - Problem Statement: Develop a program to compute the fast transpose of
// a sparse matrix using its compact (triplet) representation efficiently.

#include <iostream>
#include <vector>
using namespace std;

// Structure to represent a triplet
struct Triplet {
    int row;
    int col;
    int value;
};

// Function to convert a matrix to its triplet representation
vector<Triplet> convertToTriplet(int rows, int cols, int matrix[20][20]) {
    vector<Triplet> triplets;
    int nonZeroCount = 0;

    for (int i = 0; i < rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (matrix[i][j] != 0) {
                triplets.push_back({i, j, matrix[i][j]});
                nonZeroCount++;
            }
        }
    }

    // Insert header at beginning
    triplets.insert(triplets.begin(), {rows, cols, nonZeroCount});
    return triplets;
}

// Display triplet representation
void displayTriplet(const vector<Triplet>& triplets) {
    cout << "Row\tCol\tValue\n";
    cout << "---------------------\n";

    for (size_t i = 0; i < triplets.size(); ++i) {
        cout << triplets[i].row << "\t" << triplets[i].col << "\t" << triplets[i].value << endl;
    }
}

// FAST TRANSPOSE
vector<Triplet> fastTranspose(const vector<Triplet>& original) {
    int numRows = original[0].row;
    int numCols = original[0].col;
    int numNonZero = original[0].value;

    vector<Triplet> transposed(numNonZero + 1);
    transposed[0] = {numCols, numRows, numNonZero};

    vector<int> colCount(numCols, 0);
    vector<int> startPos(numCols, 0);

    for (size_t i = 1; i < original.size(); ++i) {
        colCount[original[i].col]++;
    }

    startPos[0] = 1;
    for (int i = 1; i < numCols; i++) {
        startPos[i] = startPos[i - 1] + colCount[i - 1];
    }

    for (size_t i = 1; i < original.size(); ++i) {
        int col = original[i].col;
        int pos = startPos[col]++;
        transposed[pos] = {original[i].col, original[i].row, original[i].value};
    }

    return transposed;
}

int main() {
    int rows, cols;
    int matrix[20][20];

    // Input matrix
    cout << "Enter number of rows: ";
    cin >> rows;
    cout << "Enter number of columns: ";
    cin >> cols;

    cout << "\nEnter matrix elements:\n";
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cin >> matrix[i][j];
        }
    }

    // Convert to triplet form
    vector<Triplet> tripletForm = convertToTriplet(rows, cols, matrix);
    cout << "\nOriginal Triplet Representation:\n";
    displayTriplet(tripletForm);

    // Perform fast transpose
    vector<Triplet> fastTransposed = fastTranspose(tripletForm);
    cout << "\nFast Transposed Triplet Representation:\n";
    displayTriplet(fastTransposed);

    return 0;
}