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

Node* rotateRight(Node* head, int k)
{
    if(head == NULL || head->next == NULL || k == 0)
        return head;
        
    //finding the last node and finding length

    Node* last = head;
    int length = 1;

    // Find length and last node
    while(last->next != NULL)
    {
        last = last->next;
        length++;
    }

    //to prevent unnecssary rotations
    k = k % length;

    //if ==0 then it means rotations give same list
    if(k == 0)
        return head;

    
    //new last node
    Node* temp = head;

    for(int i = 1; i < length - k; i++)
    {
        temp = temp->next;
    }
    Node*newHead = temp->next;

    temp->next = NULL;
    last->next = head;
    return newHead;

}