// Aim: - Problem Statement: Write a program to input marks of n students Sort the marks in ascending order using the Quick Sort algorithm without using built-in library functions and analyse the sorting algorithm pass by pass. Find the minimum and maximum marks using Divide and Conquer (recursively).

#include <iostream>
#include <vector>
#include <utility> // For std::pair

// --- Quick Sort Implementation ---
int partition(std::vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = (low - 1);

    for (int j = low; j <= high - 1; ++j) {
        if (arr[j] < pivot) {
            i++;
            std::swap(arr[i], arr[j]);
        }
    }
    std::swap(arr[i + 1], arr[high]);
    return (i + 1);
}

void quickSort(std::vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);

        // Analyze pass by pass
        std::cout << "Pass (partition around " << arr[pi] << "): ";
        for (int val : arr) {
            std::cout << val << " ";
        }
        std::cout << std::endl;

        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// --- Divide and Conquer Min/Max Implementation ---
std::pair<int, int> findMinMax(const std::vector<int>& arr, int low, int high) {
    // Base case: One element
    if (low == high) {
        return {arr[low], arr[low]};
    }
    // Base case: Two elements
    if (high == low + 1) {
        if (arr[low] > arr[high]) {
            return {arr[high], arr[low]};
        } else {
            return {arr[low], arr[high]};
        }
    }

    // Divide
    int mid = low + (high - low) / 2;
    std::pair<int, int> minMaxLeft = findMinMax(arr, low, mid);
    std::pair<int, int> minMaxRight = findMinMax(arr, mid + 1, high);

    // Conquer
    int minVal = std::min(minMaxLeft.first, minMaxRight.first);
    int maxVal = std::max(minMaxLeft.second, minMaxRight.second);

    return {minVal, maxVal};
}

int main() {
    int n;
    std::cout << "Enter the number of students: ";
    std::cin >> n;

    std::vector<int> marks(n);
    std::cout << "Enter the marks of " << n << " students:\n";
    for (int i = 0; i < n; ++i) {
        std::cin >> marks[i];
    }
    
    std::cout << "\n--- Quick Sort Pass by Pass Analysis ---\n";
    std::vector<int> sortedMarks = marks; // Work on a copy
    quickSort(sortedMarks, 0, sortedMarks.size() - 1);
    
    std::cout << "\nSorted Marks: ";
    for (int mark : sortedMarks) {
        std::cout << mark << " ";
    }
    std::cout << std::endl;

    std::cout << "\n--- Finding Min and Max using Divide and Conquer ---\n";
    std::pair<int, int> result = findMinMax(marks, 0, marks.size() - 1);
    std::cout << "Minimum marks: " << result.first << std::endl;
    std::cout << "Maximum marks: " << result.second << std::endl;

    return 0;
}