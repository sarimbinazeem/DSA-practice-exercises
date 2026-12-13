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
Node* swapPairs(Node* head)
{
    Node dummy(0);
    dummy.next = head;

    Node* prev = &dummy;

    while(prev->next != NULL && prev->next->next != NULL)
    {
        Node* first = prev->next;
        Node* second = first->next;

        // Swap the pair
        first->next = second->next;
        second->next = first;
        prev->next = second;

        // Move to the next pair
        prev = first;
    }

    return dummy.next;
}
/*
Before
prev -> first -> second -> next

After
prev -> second -> first -> next
*/