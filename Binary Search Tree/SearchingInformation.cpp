#include <iostream>
using namespace std;

class Node
{
public:
    Node* right;
    Node* left;
    int data;
};

class BST
{
public:
    Node* root;

    BST()
    {
        root = NULL;
    }

    Node* insert(int value, Node* root)
    {
        if(root == NULL)
        {
            Node* newNode = new Node;

            newNode->data = value;
            newNode->left = NULL;
            newNode->right = NULL;

            return newNode;
        }

        if(value < root->data)
        {
            root->left = insert(value, root->left);
        }
        else if(value > root->data)
        {
            root->right = insert(value, root->right);
        }

        return root;
    }

    void search(int key)
    {
        Node*temp = root;

        bool found = true;
        int comparisions = 0;
        int smaller = -1, bigger = -1;

        while(temp!= NULL){
            comparisions++;

            if(key == temp->data){
                cout<<key<<": Found,"<<comparisions<<" compared."<<endl;
                return;
            }
            else if(key < temp->data){
                bigger = temp->data;
                temp = temp->left;
            }
            else
            {
                smaller = temp->data;
                temp = temp->right;
            }

        }

        cout<< key<<": Not Found, "<<comparisions<<" compared,smaller ";
        if(smaller == -1){
            cout<<"None ";
        }
        else{
            cout<<smaller;
        }
        cout<<", bigger ";

        if(bigger == -1){
            cout<<"None ";
        }
        else{
            cout<< bigger;
        }

        cout<<"."<<endl;
    }

};

int main()
{
    BST tree;

    int tokens[] = {45, 20, 60, 10, 30, 50, 70, 25, 35};
    int n = 9;

    for(int i = 0; i < n; i++)
    {
        tree.root = tree.insert(tokens[i], tree.root);
    }

    int IDs[] = {35, 55, 5, 70};

    int num = 4;

    // Search each roll number
    for(int i = 0; i < num; i++)
    {
        tree.search(IDs[i]);
    }

    return 0;
}