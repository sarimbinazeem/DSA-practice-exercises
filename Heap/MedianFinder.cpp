
#include <iostream>
using namespace std;

class MaxHeap
{
    int arr[100];
    int size;

    void heapify(int i)
    {
        int largest = i;

        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < size && arr[left] > arr[largest])
            largest = left;

        if (right < size && arr[right] > arr[largest])
            largest = right;

        if (largest != i)
        {
            int temp = arr[i];
            arr[i] = arr[largest];
            arr[largest] = temp;

            heapify(largest);
        }
    }

public:

    MaxHeap()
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

            if (arr[i] > arr[p])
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

    int extractRoot()
    {
        int result = arr[0];

        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            heapify(0);

        return result;
    }

    int getRoot()
    {
        return arr[0];
    }

    int getSize()
    {
        return size;
    }
};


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

    int extractRoot()
    {
        int result = arr[0];

        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            heapify(0);

        return result;
    }

    int getRoot()
    {
        return arr[0];
    }

    int getSize()
    {
        return size;
    }
};


class MedianFinder
{
    MaxHeap smaller;
    MinHeap larger;

public:

    void addNum(int num)
    {
        // Insert into appropriate heap
        if (smaller.getSize() == 0 ||
            num <= smaller.getRoot())
        {
            smaller.insert(num);
        }
        else
        {
            larger.insert(num);
        }

        // Balance heap sizes
        if (smaller.getSize() > larger.getSize() + 1)
        {
            int value = smaller.extractRoot();
            larger.insert(value);
        }
        else if (larger.getSize() > smaller.getSize() + 1)
        {
            int value = larger.extractRoot();
            smaller.insert(value);
        }
    }

    double findMedian()
    {
        if (smaller.getSize() > larger.getSize())
            return smaller.getRoot();

        if (larger.getSize() > smaller.getSize())
            return larger.getRoot();

        return (smaller.getRoot() + larger.getRoot()) / 2.0;
    }
};


int main()
{
    MedianFinder mf;

    mf.addNum(5);
    cout << mf.findMedian() << endl;

    mf.addNum(15);
    cout << mf.findMedian() << endl;

    mf.addNum(1);
    cout << mf.findMedian() << endl;

    mf.addNum(3);
    cout << mf.findMedian() << endl;

    return 0;
}
