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

Node* reverseBetween(Node* head, int left, int right)
{
    if(head == NULL || left == right)
        return head;

    Node dummy(0);
    dummy.next = head;

    Node* prev = &dummy;

    // Reach node before left
    for(int i = 1; i < left; i++)
    {
        prev = prev->next;
    }

    Node* curr = prev->next;

    // Reverse the section
    for(int i = 0; i < right - left; i++)
    {
        Node* nextNode = curr->next;

        curr->next = nextNode->next;
        nextNode->next = prev->next;
        prev->next = nextNode;
    }

    return dummy.next;
}

/*
Original:
10 -> 20 -> 30 -> 40 -> 50


Reverse positions 2 to 4.

Initially:
prev = 10
curr = 20


First iteration: Move 30 before 20.
10 -> 30 -> 20 -> 40 -> 50


Second iteration: Move 40 before 30.
10 -> 40 -> 30 -> 20 -> 50


Final result:
10 -> 40 -> 30 -> 20 -> 50
*/