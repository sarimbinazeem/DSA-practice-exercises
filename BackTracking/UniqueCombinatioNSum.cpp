// arr = {10, 1, 2, 7, 6, 1, 5}
// target = 8

// We want to find unique combinations whose sum is exactly 8 (each number used once).

// Valid combinations are:
// { 1 1 6 }
// { 1 2 5 }
// { 1 7 }
// { 2 6 }

#include <iostream>
using namespace std;

void sortArray(int arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void combinationSum2(int arr[], int size, int index, int current[], int currentSize, int sum, int target)
{
    if (sum == target) {
        cout << "{ ";

        for (int i = 0; i < currentSize; i++)
        {
            cout << current[i] << " ";
        }

        cout << "}" << endl;
        return;       
    }

    // If sum becomes greater than target we return
    if (sum > target) return;

    // If we go to the end of array therefore no items left
    if (index == size) return;

    // 1. TAKE: Put this into current
    current[currentSize] = arr[index];

    // Since each element can only be used ONCE, move to index + 1
    combinationSum2(arr, size, index + 1, current, currentSize + 1, sum + arr[index], target);

    // 2. SKIP (Backtrack):
    // Skip all consecutive duplicate values so we don't generate duplicate combinations
    while (index + 1 < size && arr[index] == arr[index + 1]) {
        index++;
    }

    // Move to the next distinct element without adding arr[index]
    combinationSum2(arr, size, index + 1, current, currentSize, sum, target);
}

int main()
{
    int arr[] = {10, 1, 2, 7, 6, 1, 5};
    int size = 7;
    int target = 8;

    // Sorting is required to group duplicates together
    sortArray(arr, size);

    int current[100];

    combinationSum2(arr, size, 0, current, 0, 0, target);

    return 0;
}
