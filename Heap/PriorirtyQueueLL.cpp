
#include <iostream>
using namespace std;

class PriorityQueue
{
    struct Node
    {
        int data;
        Node* next;
    };

    Node* front;

public:

    PriorityQueue()
    {
        front = NULL;
    }

    void insert(int value)
    {
        Node* newNode = new Node;

        newNode->data = value;
        newNode->next = NULL;

        //we insert in LL in descending order
        if (front == NULL || value > front->data)
        {
            newNode->next = front;
            front = newNode;
            return;
        }

        Node* temp = front;

        while (temp->next != NULL &&
               temp->next->data >= value)
        {
            temp = temp->next;
        }

        newNode->next = temp->next;
        temp->next = newNode;
    }

    int getHighestPriority()
    {
        if (front == NULL)
            return -1;

        return front->data;
    }

    int deleteHighestPriority()
    {
        if (front == NULL)
            return -1;

        Node* temp = front;

        int deleted = temp->data;

        front = front->next;

        delete temp;

        return deleted;
    }

    void display()
    {
        Node* temp = front;

        while (temp != NULL)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }

        cout << endl;
    }

    ~PriorityQueue()
    {
        while (front != NULL)
        {
            Node* temp = front;
            front = front->next;
            delete temp;
        }
    }
};

int main()
{
    PriorityQueue pq;

    pq.insert(30);
    pq.insert(10);
    pq.insert(50);
    pq.insert(20);

    pq.display();

    cout << "Highest: "
         << pq.getHighestPriority() << endl;

    cout << "Deleted: "
         << pq.deleteHighestPriority() << endl;

    pq.display();

    return 0;
}
