#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node*next;
        Node*prev;
};

void removeDuplicates(Node* head)
{
    Node* current = head;

    while(current != NULL)
    {
        Node* runner = current;

        while(runner->next != NULL)
        {
            if(runner->next->data == current->data)
            {
                Node* del = runner->next;

                runner->next = del->next;

                delete del;
            }
            else
            {
                runner = runner->next;
            }
        }

        current = current->next;
    }
}