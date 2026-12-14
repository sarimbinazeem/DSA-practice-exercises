#include <iostream>

using namespace std;

// Helper function to maintain the Max Heap property
void heapify(int arr[], int n, int i) {
    int largest = i;       // Initialize largest as root
    int left = 2 * i + 1;  // Left child index
    int right = 2 * i + 2; // Right child index

    // Check if left child is larger than root
    if (left < n && arr[left] > arr[largest]) {
        largest = left;
    }

    // Check if right child is larger than largest so far
    if (right < n && arr[right] > arr[largest]) {
        largest = right;
    }

    // If largest is not root, swap and continue heapifying down
    if (largest != i) {
        int temp = arr[i];
        arr[i] = arr[largest];
        arr[largest] = temp;

        heapify(arr, n, largest);
    }
}

void printKLargest(int arr[], int n, int k) {
    // 1. Build a Max Heap
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // 2. Extract and print the root K times
    int heapSize = n;
    for (int i = 0; i < k; i++) {
        // Print the current largest element
        cout << arr[0] << " ";

        // Move the last element to the root and shrink the heap
        arr[0] = arr[heapSize - 1];
        heapSize--;

        // Restore Max Heap property
        heapify(arr, heapSize, 0);
    }
    cout << endl;
}

int main() {
    int nums[] = {3, 2, 1, 5, 6, 4};
    int n = sizeof(nums) / sizeof(nums[0]);
    int k = 3;

    cout << "The " << k << " largest elements are: ";
    printKLargest(nums, n, k); // Output: 6 5 4
    return 0;
}
