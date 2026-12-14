
#include <iostream>
using namespace std;

struct Element
{
    int value;
    int frequency;
};

class MinHeap
{
    Element arr[100];
    int size;

    void heapify(int i)
    {
        int smallest = i;

        int left = 2 * i + 1;
        int right = 2 * i + 2;

        if (left < size &&
            arr[left].frequency < arr[smallest].frequency)
            smallest = left;

        if (right < size &&
            arr[right].frequency < arr[smallest].frequency)
            smallest = right;

        if (smallest != i)
        {
            Element temp = arr[i];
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

    void insert(Element e)
    {
        int i = size;

        arr[size] = e;
        size++;

        while (i > 0)
        {
            int p = (i - 1) / 2;

            if (arr[i].frequency < arr[p].frequency)
            {
                Element temp = arr[i];
                arr[i] = arr[p];
                arr[p] = temp;

                i = p;
            }
            else
                break;
        }
    }

    void removeMin()
    {
        arr[0] = arr[size - 1];
        size--;

        if (size > 0)
            heapify(0);
    }

    Element getMin()
    {
        return arr[0];
    }

    int getSize()
    {
        return size;
    }

    void display()
    {
        for (int i = 0; i < size; i++)
            cout << arr[i].value << " ";

        cout << endl;
    }
};

void topKFrequent(int input[], int n, int k)
{
    int frequency[1000] = {0};

    for (int i = 0; i < n; i++)
        frequency[input[i]]++;

    //now we construct frequncy array using minheap
    MinHeap heap;

    for (int i = 0; i < 1000; i++)
    {
        if (frequency[i] > 0)
        {
            Element e;

            e.value = i;
            e.frequency = frequency[i];

            //if there are not already k elements then insert nomrally
            if (heap.getSize() < k)
            {
                heap.insert(e);
            }
            else if (e.frequency > heap.getMin().frequency)
            {
                //if the most minimum of the minheap has lesser than the new frequency
                //then replace it
                heap.removeMin();
                heap.insert(e);
            }
        }
    }

    cout << "Top K Frequent Elements: ";
    heap.display();
}

int main()
{
    int arr[] = {1, 1, 1, 2, 2, 3};

    topKFrequent(arr, 6, 2);

    return 0;
}
