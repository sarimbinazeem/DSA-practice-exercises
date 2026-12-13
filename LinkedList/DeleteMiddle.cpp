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

Node* deleteMiddle(Node* head)
{
    if(head == NULL)
        return NULL;

    if(head->next == NULL)
    {
        delete head;
        return NULL;
    }

    Node* slow = head;
    Node* fast = head;
    Node* prev = NULL;

    while(fast != NULL && fast->next != NULL)
    {
        prev = slow;
        slow = slow->next;
        fast = fast->next->next;
    }

    prev->next = slow->next;

    delete slow;

    return head;
}