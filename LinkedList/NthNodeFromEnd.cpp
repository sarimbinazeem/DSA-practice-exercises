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

Node* removeNthFromEnd(Node*head,int n){
    Node dummy(-1);
    dummy.next = head;

    Node*slow = &dummy;
    Node*fast = &dummy;

    for(int i = 0 ; i <n ; i++){
        fast = fast->next;
    }

    while(fast->next != NULL){
        slow = slow->next;
        fast = fast->next;
    }

    //slow has the n-1th node from end becuase of dummy
    Node*del = slow->next;
    slow->next = del->next;
    delete del;
    return dummy.next;

}