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

Node*  removeOccurances(Node*head, int value){
    Node dummy(-1);
    dummy.next = head;

    Node*temp = &dummy;
    while(temp->next != NULL){
        if(temp->next->data == value){
            Node*del = temp->next;
            temp->next = del->next;
            delete del;
        }
        else{
            temp = temp->next;
        }
    }

     return dummy.next;
}