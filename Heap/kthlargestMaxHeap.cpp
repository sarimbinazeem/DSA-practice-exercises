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

int findKthLargest(int arr[], int n, int k) {
    // 1. Build a Max Heap (start from the last non-leaf node and move up)
    for (int i = n / 2 - 1; i >= 0; i--) {
        heapify(arr, n, i);
    }

    // 2. Delete the root K-1 times
    int heapSize = n;
    for (int i = 0; i < k - 1; i++) {
        // Move current root (largest) to the end of the active heap
        arr[0] = arr[heapSize - 1];
        heapSize--; // Shrink the active heap size

        // Restore Max Heap property for the new root
        heapify(arr, heapSize, 0);
    }

    // 3. The current root is the Kth largest
    return arr[0];
}

int main() {
    int nums[] = {3, 2, 1, 5, 6, 4};
    int n = sizeof(nums) / sizeof(nums[0]);
    int k = 2;

    cout << findKthLargest(nums, n, k) << endl; // Output: 5
    return 0;
}
