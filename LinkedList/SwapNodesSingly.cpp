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

void swapNodes(Node* a, Node* b)
{
    if (a == b || a == NULL || b == NULL)
        return;

    // 1. Find previous nodes of 'a' and 'b' by traversing from head
    Node* aprev = NULL;
    Node* curr = head;
    while (curr != NULL && curr != a)
    {
        aprev = curr;
        curr = curr->next;
    }

    Node* bprev = NULL;
    curr = head;
    while (curr != NULL && curr != b)
    {
        bprev = curr;
        curr = curr->next;
    }

    // If either 'a' or 'b' is not in the list, exit
    if (a == NULL || b == NULL)
        return;

    // 2. Update previous pointers (or head if one of them is head)
    if (aprev != NULL)
        aprev->next = b;
    else
        head = b;

    if (bprev != NULL)
        bprev->next = a;
    else
        head = a;

    // 3. Swap their 'next' pointers (handles both adjacent and non-adjacent nodes!)
    Node* temp = a->next;
    a->next = b->next;
    b->next = temp;
}
