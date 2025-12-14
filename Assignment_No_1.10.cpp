// Aim: - Problem Statement: Write a program to arrange the list of employees as per the average
// of their height and weight by using Merge and Selection sorting method. Analyse their time
// complexities and conclude which algorithm will take less time to sort the list.

#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Structure to represent an employee
struct Employee {
    string name;
    double height;
    double weight;
    double average;
};

void calculateAverage(Employee& emp) {
    emp.average = (emp.height + emp.weight) / 2.0;
}

void printEmployees(const vector<Employee>& employees) {
    for (const auto& emp : employees) {
        cout << "Name: " << emp.name
             << ", Avg: " << emp.average
             << " (H: " << emp.height
             << ", W: " << emp.weight << ")\n";
    }
}

// Selection Sort
void selectionSort(vector<Employee>& employees) {
    int n = employees.size();
    for (int i = 0; i < n - 1; ++i) {
        int min_idx = i;
        for (int j = i + 1; j < n; ++j) {
            if (employees[j].average < employees[min_idx].average) {
                min_idx = j;
            }
        }
        if (min_idx != i) swap(employees[i], employees[min_idx]);
    }
}

// Merge Sort
void merge(vector<Employee>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Employee> L(n1), R(n2);

    for (int i = 0; i < n1; ++i) L[i] = arr[left + i];
    for (int j = 0; j < n2; ++j) R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;

    while (i < n1 && j < n2) {
        if (L[i].average <= R[j].average) arr[k++] = L[i++];
        else arr[k++] = R[j++];
    }

    while (i < n1) arr[k++] = L[i++];
    while (j < n2) arr[k++] = R[j++];
}

void mergeSort(vector<Employee>& arr, int left, int right) {
    if (left >= right) return;
    int mid = left + (right - left) / 2;
    mergeSort(arr, left, mid);
    mergeSort(arr, mid + 1, right);
    merge(arr, left, mid, right);
}

int main() {
    int n;
    cout << "Enter number of employees: ";
    cin >> n;
    cin.ignore(); // clear newline buffer

    vector<Employee> employees(n);

    // Input employee details
    for (int i = 0; i < n; i++) {
        cout << "\nEnter details for Employee " << i + 1 << endl;

        cout << "Name: ";
        getline(cin, employees[i].name);

        cout << "Height: ";
        cin >> employees[i].height;

        cout << "Weight: ";
        cin >> employees[i].weight;

        cin.ignore(); // clear newline buffer
        calculateAverage(employees[i]);
    }

    vector<Employee> employeesForSelection = employees;
    vector<Employee> employeesForMerge = employees;

    cout << "\nOriginal Employee List:\n";
    printEmployees(employees);

    cout << "\nSorting with Selection Sort...\n";
    selectionSort(employeesForSelection);
    printEmployees(employeesForSelection);

    cout << "\nSorting with Merge Sort...\n";
    mergeSort(employeesForMerge, 0, employeesForMerge.size() - 1);
    printEmployees(employeesForMerge);

    cout << "\n--- Time Complexity Analysis and Conclusion ---\n";
    cout << "Selection Sort Time Complexity: O(n^2)\n";
    cout << "Merge Sort Time Complexity: O(n log n)\n";
    cout << "Conclusion: For a large number of employees, Merge Sort takes less time due to better time complexity.\n";

    return 0;
}