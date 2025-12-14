// Aim : - Problem Statement: Implement basic string operations such as 
// length calculation, copy, reverse, and concatenation using character 
// single dimensional arrays without using built-in string library functions.

#include <iostream>
using namespace std;

// Function to calculate string length
int stringLength(const char str[]) {
    int length = 0;
    while (str[length] != '\0') {
        length++;
    }
    return length;
}

// Function to copy a string
void stringCopy(char dest[], const char src[]) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0'; 
}

// Function to reverse a string
void stringReverse(char str[]) {
    int length = stringLength(str);
    int start = 0, end = length - 1;
    char temp;

    while (start < end) {
        temp = str[start];
        str[start] = str[end];
        str[end] = temp;

        start++;
        end--;
    }
}

// Function to concatenate two strings
void stringConcatenate(char dest[], const char src[]) {
    int destLength = stringLength(dest);
    int i = 0;

    while (src[i] != '\0') {
        dest[destLength + i] = src[i];
        i++;
    }
    dest[destLength + i] = '\0';
}

int main() {
    char str1[100], str2[100], copied[100];

    // Input string for length and copy
    cout << "Enter first string: ";
    cin.getline(str1, 100);

    cout << "Length of string: " << stringLength(str1) << endl;

    stringCopy(copied, str1);
    cout << "Copied String: " << copied << endl;

    // Reverse
    stringReverse(str1);
    cout << "Reversed String: " << str1 << endl;

    // Input second string and concatenate
    cout << "Enter second string to concatenate: ";
    cin.getline(str2, 100);

    stringConcatenate(copied, str2);
    cout << "Concatenated String: " << copied << endl;

    return 0;
}
