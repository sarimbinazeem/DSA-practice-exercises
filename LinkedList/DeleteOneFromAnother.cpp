#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node*next;
};


//L1 -> A,B,C,D,E
// L2 -> 2,4,8
void deleteLL(Node*&head, Node*L2)
{
    Node*current = head;
    Node*previous = NULL;

    int count = 1;

    while(current != NULL){
        while(L2->data  < count && L2 != NULL){
            L2= L2->next;
        }

        if(L2->data == count && L2 != NULL){
            Node *temp = current;

            current = current->next;
            if(previous == NULL){
                head = current;
            }
            else{
                previous->next = current;
            }
            delete temp;

            L2 = L2->next;
        }
        else
        {
            previous = current;
            current = current->next;
        }

        count++;
    }
}