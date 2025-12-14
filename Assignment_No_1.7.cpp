// Aim:- Problem Statement: WAP to implement Bubble Sort and Quick Sort on a 1D array 
// of Student structure (contains student name, student roll no, total_marks), 
// with key as student_roll_no. And count the number of swap performed by each method.

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Structure to represent a student
struct Student {
    string name;
    int rollNo;
    double totalMarks;
};

// --- Bubble Sort Implementation ---
long long bubbleSort(vector<Student>& students) {
    long long swapCount = 0;
    int n = students.size();
    bool swapped;

    for (int i = 0; i < n - 1; ++i) {
        swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (students[j].rollNo > students[j + 1].rollNo) {
                swap(students[j], students[j + 1]);
                swapCount++;
                swapped = true;
            }
        }
        if (!swapped) break;
    }
    return swapCount;
}

// --- Quick Sort Implementation ---
int partition(vector<Student>& students, int low, int high, long long& swapCount) {
    int pivot = students[high].rollNo;
    int i = (low - 1);

    for (int j = low; j <= high - 1; ++j) {
        if (students[j].rollNo < pivot) {
            i++;
            if (i != j) {
                swap(students[i], students[j]);
                swapCount++;
            }
        }
    }
    if (students[i + 1].rollNo != students[high].rollNo) {
        swap(students[i + 1], students[high]);
        swapCount++;
    }
    return (i + 1);
}

void quickSort(vector<Student>& students, int low, int high, long long& swapCount) {
    if (low < high) {
        int pi = partition(students, low, high, swapCount);
        quickSort(students, low, pi - 1, swapCount);
        quickSort(students, pi + 1, high, swapCount);
    }
}

// Display function
void printStudents(const vector<Student>& students) {
    for (const auto& student : students) {
        cout << "Name: " << student.name 
             << ", Roll No: " << student.rollNo 
             << ", Marks: " << student.totalMarks << endl;
    }
}

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;
    cin.ignore(); // clear buffer

    vector<Student> students(n);

    // Input Student Details one by one
    for (int i = 0; i < n; i++) {
        cout << "\nEnter details for Student " << i + 1 << ":\n";

        cout << "Name: ";
        getline(cin, students[i].name);

        cout << "Roll No: ";
        cin >> students[i].rollNo;

        cout << "Total Marks: ";
        cin >> students[i].totalMarks;

        cin.ignore(); // handle next newline
    }

    // Make copies for sorting
    vector<Student> studentsForBubble = students;
    vector<Student> studentsForQuick = students;

    // Bubble Sort
    cout << "\nOriginal list for Bubble Sort:\n";
    printStudents(studentsForBubble);

    long long bubbleSwaps = bubbleSort(studentsForBubble);
    cout << "\nList after Bubble Sort:\n";
    printStudents(studentsForBubble);
    cout << "Total swaps for Bubble Sort: " << bubbleSwaps << endl;

    cout << "\n----------------------------------------\n";

    // Quick Sort
    cout << "Original list for Quick Sort:\n";
    printStudents(studentsForQuick);

    long long quickSwaps = 0;
    quickSort(studentsForQuick, 0, studentsForQuick.size() - 1, quickSwaps);

    cout << "\nList after Quick Sort:\n";
    printStudents(studentsForQuick);
    cout << "Total swaps for Quick Sort: " << quickSwaps << endl;

    return 0;
}
