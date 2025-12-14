#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Structure to represent a student
struct Student {
    string name;
    double marks;
    int rollNo;
};

// Function to print the list of students
void printStudents(const vector<Student>& students) {
    for (const auto& student : students) {
        cout << "Name: " << student.name << ", Marks: " << student.marks << ", Roll No: " << student.rollNo << endl;
    }
}

// Bubble Sort implementation
void bubbleSortByMarks(vector<Student>& students) {
    int n = students.size();
    for (int i = 0; i < n - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < n - i - 1; ++j) {
            if (students[j].marks < students[j + 1].marks) {   // Descending order
                swap(students[j], students[j + 1]);
                swapped = true;
            }
        }
        cout << "--- Pass " << i + 1 << " ---" << endl;
        printStudents(students);

        if (!swapped) break;
    }
}

int main() {
    int n;
    cout << "Enter the number of students: ";
    cin >> n;
    cin.ignore(); // clear leftover newline

    vector<Student> students(n);

    cout << "Enter student details one by one:\n";
    for (int i = 0; i < n; i++) {
        cout << "\nStudent " << i + 1 << " Name: ";
        getline(cin, students[i].name);     // Name input with newline

        cout << "Student " << i + 1 << " Marks: ";
        cin >> students[i].marks;           // Marks input
        cin.ignore();                       // clear buffer for next getline
    }

    cout << "\nOriginal student list:\n";
    printStudents(students);

    cout << "\nSorting students by marks (Bubble Sort, pass by pass):\n";
    bubbleSortByMarks(students);

    for (int i = 0; i < n; i++) {
        students[i].rollNo = i + 1;
    }

    cout << "\nFinal list with assigned roll numbers:\n";
    printStudents(students);

    return 0;
}
