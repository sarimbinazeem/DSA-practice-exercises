#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node*next;
};

Node* reverseKGroup(Node* head, int k)
{
    
    if(head == NULL || k <= 1)
        return head;

    Node dummy;
    dummy.data = 0;
    dummy.next = head;

    Node* groupPrev = &dummy;

    while(true){
        Node*Kth = groupPrev;
        for(int i = 0 ; i< k && Kth!= NULL ; i++){
            Kth=Kth->next;
        }
        // Not enough nodes
        if(Kth == NULL)
            break;
        
            //we need to go to this node
         Node* groupNext = Kth->next;
        //reversing
        Node* prev = groupNext;
        Node* curr = groupPrev->next;

        while(curr!= groupNext){
            Node*next = curr->next;
            curr->next = prev;
            prev = curr;
            curr = next;            
        }

        //connecting these reversed k back to the list
        Node*oldStart = groupPrev->next;
        groupPrev->next = Kth;
        groupPrev = oldStart;

    }

    return dummy.next;
}