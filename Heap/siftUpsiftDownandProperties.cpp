
#include <iostream>
using namespace std;

class Heap
{
    int arr[100];
    int size;
    bool isMax;

public:

    Heap(bool maxHeap)
    {
        size = 0;
        isMax = maxHeap;
    }

    bool hasHigherPriority(int a, int b)
    {
        if (isMax)
            return a > b;

        return a < b;
    }

    // Find parent, left and right child
    int parent(int i)
    {
        if (i == 0)
            return -1;

        return (i - 1) / 2;
    }

    int leftChild(int i)
    {
        return 2 * i + 1;
    }

    int rightChild(int i)
    {
        return 2 * i + 2;
    }

    // Display heap
    void display()
    {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";

        cout << endl;
    }

    // Find root (maximum or minimum)
    int getRoot()
    {
        if (size == 0)
            return -1;

        return arr[0];
    }

    // Sift Up
    void insert(int value)
    {
        if (size == 100)
        {
            cout << "Heap is full\n";
            return;
        }

        int i = size;
        arr[size] = value;
        size++;

        while (i > 0)
        {
            int p = parent(i);

            if (hasHigherPriority(arr[i], arr[p]))
            {
                int temp = arr[i];
                arr[i] = arr[p];
                arr[p] = temp;

                i = p;
            }
            else
                break;
        }
    }

    // Sift Down / Heapify
    void heapify(int i)
    {
        int best = i;

        int left = leftChild(i);
        int right = rightChild(i);

        if (left < size &&
            hasHigherPriority(arr[left], arr[best]))
        {
            best = left;
        }

        if (right < size &&
            hasHigherPriority(arr[right], arr[best]))
        {
            best = right;
        }

        if (best != i)
        {
            int temp = arr[i];
            arr[i] = arr[best];
            arr[best] = temp;

            heapify(best);
        }
    }

    // Delete root
    int deleteRoot()
    {
        if (size == 0)
        {
            cout << "Heap is empty\n";
            return -1;
        }

        int deleted = arr[0];

        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            heapify(0);

        return deleted;
    }

    // Bottom-up construction
    void buildHeap(int input[], int n)
    {
        if (n > 100)
        {
            cout << "Array is too large\n";
            return;
        }

        size = n;

        for (int i = 0; i < n; i++)
            arr[i] = input[i];

        for (int i = size / 2 - 1; i >= 0; i--)
            heapify(i);
    }
};

int main()
{
    int values[] = {10, 20, 15, 30, 40};

    cout << "MAX HEAP\n";

    Heap maxHeap(true);

    maxHeap.buildHeap(values, 5);
    maxHeap.display();

    cout << "Root: " << maxHeap.getRoot() << endl;

    maxHeap.insert(50);
    maxHeap.display();

    cout << "Deleted: " << maxHeap.deleteRoot() << endl;
    maxHeap.display();


    cout << "\nMIN HEAP\n";

    Heap minHeap(false);

    minHeap.buildHeap(values, 5);
    minHeap.display();

    cout << "Root: " << minHeap.getRoot() << endl;

    minHeap.insert(5);
    minHeap.display();

    cout << "Deleted: " << minHeap.deleteRoot() << endl;
    minHeap.display();

    return 0;
}
