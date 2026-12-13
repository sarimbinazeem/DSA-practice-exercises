#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node*next;
        Node*prev;
};

void reverse(Node*head){
    Node*current = head;
    Node*temp = NULL;

    //we swap next and pre
    while(current!=NULL){
        temp = current->prev;
        current->prev = current->next;
        current->next = temp;

        current = current->prev;
    }

    head = temp->prev;
}