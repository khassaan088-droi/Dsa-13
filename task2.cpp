#include <iostream>
#include <string>
using namespace std;

class Student {
public:
    string name;
    int marks;
    Student() {
        name = "";
        marks = 0;
    }
    Student(string n, int m) {
        name = n;
        marks = m;
    }
};
void printList(Student arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << "  " << (i + 1) << ". " << arr[i].name << " - " << arr[i].marks << endl;
    }
}

void copyList(Student src[], Student dest[], int n) {
    for (int i = 0; i < n; i++) {
        dest[i] = src[i];
    }
}

void bubbleSortDesc(Student arr[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        bool swapped = false;
        for (int j = 0; j < n - 1 - i; j++) {
            comparisons++;
            if (arr[j].marks < arr[j + 1].marks) {
                Student temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
                swaps++;
                swapped = true;
            }
        }
        if (!swapped) {
            break;
        }
    }
}

void selectionSortDesc(Student arr[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 0; i < n - 1; i++) {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparisons++;
            if (arr[j].marks > arr[maxIdx].marks) {
                maxIdx = j;
            }
        }
        if (maxIdx != i) {
            Student temp = arr[i];
            arr[i] = arr[maxIdx];
            arr[maxIdx] = temp;
            swaps++;
        }
    }
}

void insertionSortDesc(Student arr[], int n, int& comparisons, int& swaps) {
    comparisons = 0;
    swaps = 0;

    for (int i = 1; i < n; i++) {
        Student key = arr[i];
        int j = i - 1;

        while (j >= 0) {
            comparisons++;
            if (arr[j].marks < key.marks) {
                arr[j + 1] = arr[j];
                swaps++; // shifting an element right to make space
                j--;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
    }
}

int main() {
    const int N = 6;
    Student original[N] = {
        Student("Ali", 78),
        Student("Hassaan", 92),
        Student("Hassan", 65),
        Student("Zainab", 88),
        Student("Hamza", 78),
        Student("Aymen", 95)
    };

    cout << "=== Original Unsorted List ===" << endl;
    printList(original, N);

    Student bubbleArr[N];
    Student selectionArr[N];
    Student insertionArr[N];

    copyList(original, bubbleArr, N);
    copyList(original, selectionArr, N);
    copyList(original, insertionArr, N);

    int comps = 0, swaps = 0;

    // 1. Bubble Sort
    bubbleSortDesc(bubbleArr, N, comps, swaps);
    cout << "\n=== Bubble Sort (Descending) ===" << endl;
    printList(bubbleArr, N);
    cout << "Total Comparisons: " << comps << endl;
    cout << "Total Swaps: " << swaps << endl;

    // 2. Selection Sort
    selectionSortDesc(selectionArr, N, comps, swaps);
    cout << "\n=== Selection Sort (Descending) ===" << endl;
    printList(selectionArr, N);
    cout << "Total Comparisons: " << comps << endl;
    cout << "Total Swaps: " << swaps << endl;

    // 3. Insertion Sort
    insertionSortDesc(insertionArr, N, comps, swaps);
    cout << "\n=== Insertion Sort (Descending) ===" << endl;
    printList(insertionArr, N);
    cout << "Total Comparisons: " << comps << endl;
    cout << "Total Swaps/Shifts: " << swaps << endl;

    return 0;
}