
#include <iostream>
using namespace std;

class PriorityQueue
{
    int arr[100];
    int size;

public:

    PriorityQueue()
    {
        size = 0;
    }

    void insert(int value)
    {
        if (size == 100)
            return;

        arr[size] = value;
        size++;
    }

    int getHighestPriority()
    {
        if (size == 0)
            return -1;

        int highest = 0;

        for (int i = 1; i < size; i++)
        {
            if (arr[i] > arr[highest])
                highest = i;
        }

        return arr[highest];
    }

    int deleteHighestPriority()
    {
        if (size == 0)
            return -1;

        int highest = 0;

        for (int i = 1; i < size; i++)
        {
            if (arr[i] > arr[highest])
                highest = i;
        }

        int deleted = arr[highest];

        for (int i = highest; i < size - 1; i++)
            arr[i] = arr[i + 1];

        size--;

        return deleted;
    }

    void display()
    {
        for (int i = 0; i < size; i++)
            cout << arr[i] << " ";

        cout << endl;
    }
};

int main()
{
    PriorityQueue pq;

    pq.insert(30);
    pq.insert(10);
    pq.insert(50);
    pq.insert(20);

    cout << "Highest Priority: "
         << pq.getHighestPriority() << endl;

    cout << "Deleted: "
         << pq.deleteHighestPriority() << endl;

    pq.display();

    return 0;
}
