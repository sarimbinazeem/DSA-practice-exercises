
#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node* next;

    Node(int value)
    {
        data = value;
        next = NULL;
    }
};

class Queue
{
private:
    Node* front;
    Node* rear;

public:
    Queue()
    {
        front = NULL;
        rear = NULL;
    }

    bool isEmpty()
    {
        return front == NULL;
    }

    void enqueue(int value)
    {
        Node* newNode = new Node(value);

        if(isEmpty())
        {
            front = rear = newNode;
        }
        else
        {
            rear->next = newNode;
            rear = newNode;
        }
    }

    int dequeue()
    {
        if(isEmpty())
            return -1;

        Node* temp = front;
        int value = temp->data;

        front = front->next;

        if(front == NULL)
            rear = NULL;

        delete temp;

        return value;
    }

    int getFront()
    {
        if(isEmpty())
            return -1;

        return front->data;
    }

    void swapWith(Queue &other)
    {
        Node* tempFront = front;
        Node* tempRear = rear;

        front = other.front;
        rear = other.rear;

        other.front = tempFront;
        other.rear = tempRear;
    }

    ~Queue()
    {
        while(!isEmpty())
            dequeue();
    }
};

class MyStack
{
private:
    Queue q1, q2;

public:
    // Make push expensive
    void push(int value)
    {
        q2.enqueue(value);

        while(!q1.isEmpty())
        {
            q2.enqueue(q1.dequeue());
        }

        q1.swapWith(q2);
    }

    // Remove top element
    int pop()
    {
        if(q1.isEmpty())
            return -1;

        return q1.dequeue();
    }

    // Return top element
    int top()
    {
        return q1.getFront();
    }

    bool empty()
    {
        return q1.isEmpty();
    }
};

int main()
{
    MyStack s;

    s.push(10);
    s.push(20);
    s.push(30);

    cout << "Top: " << s.top() << endl;

    cout << "Pop: " << s.pop() << endl;

    cout << "Top: " << s.top() << endl;

    return 0;
}
