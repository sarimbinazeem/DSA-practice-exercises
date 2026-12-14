/*
Step 2: Dry run
Initial ropes:
[4, 3, 2, 6]


Build Min Heap:
       2
      / \
     3   4
    /
   6


Iteration 1

Extract two smallest:
2 and 3


New rope:
2 + 3 = 5


Cost:
Total = 5


Insert 5.

Remaining:
[4, 5, 6]


Iteration 2

Extract:
4 and 5


New rope:
4 + 5 = 9


Cost:
Total = 5 + 9 = 14


Remaining:
[6, 9]


Iteration 3

Extract:
6 and 9


New rope:
6 + 9 = 15


Cost:
Total = 5 + 9 + 15 = 29


Final answer
29
*/
#include <iostream>
using namespace std;

class MinHeap
{
    int arr[100];
    int size;

    void heapify(int i)
    {
        int smallest = i;

        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < size && arr[left] < arr[smallest])
            smallest = left;

        if (right < size && arr[right] < arr[smallest])
            smallest = right;

        if (smallest != i)
        {
            int temp = arr[i];
            arr[i] = arr[smallest];
            arr[smallest] = temp;

            heapify(smallest);
        }
    }

public:

    MinHeap()
    {
        size = 0;
    }

    void insert(int value)
    {
        int i = size;

        arr[size] = value;
        size++;

        while (i > 0)
        {
            int p = (i - 1) / 2;

            if (arr[i] < arr[p])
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

    int extractMin()
    {
        int result = arr[0];

        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            heapify(0);

        return result;
    }

    int getSize()
    {
        return size;
    }

    void buildHeap(int input[], int n)
    {
        size = n;

        for (int i = 0; i < n; i++)
            arr[i] = input[i];

        for (int i = size / 2 - 1; i >= 0; i--)
            heapify(i);
    }
};

int minimumCost(int ropes[], int n)
{
    MinHeap heap;

    heap.buildHeap(ropes, n);

    int totalCost = 0;

    while (heap.getSize() > 1)
    {
        int first = heap.extractMin();
        int second = heap.extractMin();

        int cost = first + second;

        totalCost += cost;

        heap.insert(cost);
    }

    return totalCost;
}

int main()
{
    int ropes[] = {4, 3, 2, 6};

    cout << "Minimum Cost: "
         << minimumCost(ropes, 4);

    return 0;
}
