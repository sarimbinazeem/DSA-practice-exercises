#include <iostream>
using namespace std;

class Node{
    public:
        int data;
        Node*next;
};

int main(){
    int N,K;

    cout<<"Enter N: ";
    cin>>N;

    cout<< "Enter K: ";
    cin >> K;

    Node*head = NULL;
    Node*tail = NULL;

    for(int i = 1 ; i <= N  ;i++){
        Node* newNode = new Node;

        newNode->data = i;
        newNode->next = NULL;

        if(head== NULL){
            head = newNode;
            tail = newNode;
        }
        else{
            tail->next = newNode;
            tail = newNode;
        }
    }

    tail->next = head;

    int count = N;
    Node*current = head;
    Node*previous = tail;

    while(count >1){
        for(int i = 1 ; i<K ; i++){
            previous = current;
            current = current->next;
        }

        cout << "Eliminated: " << current->data << endl;

        previous->next = current->next;
        Node*temp = current;
        current = current->next;
        delete temp;
        count--;
    }
    cout << "Winner: " << current->data << endl;

    delete current;

    return 0;
}