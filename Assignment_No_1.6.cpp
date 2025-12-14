// Aim: - Problem Statement: In Computer Engg. Dept. of VIT there are S.Y., T.Y., and B.Tech. students. Assume that all these students are on ground for a function. We need to identify a student of S.Y. div. (X) whose name is "XYZ" and roll no. is "17". Apply appropriate Searching method to identify the required student.

#include <iostream>
#include <string>
using namespace std;

struct Student {
    string name;
    int rollNo;
    string division;
    string year; 
};

int main() {
    int n;
    cout << "Enter number of students: ";
    cin >> n;

    Student students[n];
cin.ignore(); // clear input buffer before using getline

for (int i = 0; i < n; i++) {
    cout << "Enter details for Student " << i + 1 << ":\n";

    cout << "Name: ";
    getline(cin, students[i].name);

    cout << "Roll No: ";
    cin >> students[i].rollNo;

    cout << "Division: ";
    cin >> students[i].division;

    cout << "Year: ";
    cin >> students[i].year;

    cin.ignore(); // clear newline before next getline
    cout << "\n";
}


    string searchName, searchDiv, searchYear;
    int searchRoll;
    cout << "\nEnter student name to search: ";
    cin >> searchName;
    cout << "\nEnter roll number: ";
    cin >> searchRoll;
    cout << "\nEnter division: ";
    cin >> searchDiv;
    cout << "\n year (S.Y./T.Y./B.Tech): ";
    cin >> searchYear;

    bool found = false;
    for (int i = 0; i < n; i++) {
        if (students[i].name == searchName && 
            students[i].rollNo == searchRoll &&
            students[i].division == searchDiv &&
            students[i].year == searchYear) {
            
            cout << "\nStudent found: " << students[i].name 
                 << " \nRoll No: " << students[i].rollNo 
                 << " \nDivision: " << students[i].division 
                 << " \nYear: " << students[i].year << endl;
            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nStudent not found!\n";
    }

    return 0;
}
