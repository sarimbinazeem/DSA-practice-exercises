
class MyCircularQueue
{
    int* arr;
    int front, rear;
    int count, capacity;

public:
    MyCircularQueue(int k)
    {
        capacity = k;
        arr = new int[k];

        front = 0;
        rear = -1;
        count = 0;
    }

    bool enQueue(int value)
    {
        if(isFull())
            return false;

        rear = (rear + 1) % capacity;

        arr[rear] = value;
        count++;

        return true;
    }

    bool deQueue()
    {
        if(isEmpty())
            return false;

        front = (front + 1) % capacity;
        count--;

        return true;
    }

    int Front()
    {
        if(isEmpty())
            return -1;

        return arr[front];
    }

    int Rear()
    {
        if(isEmpty())
            return -1;

        return arr[rear];
    }

    bool isEmpty()
    {
        return count == 0;
    }

    bool isFull()
    {
        return count == capacity;
    }
};
