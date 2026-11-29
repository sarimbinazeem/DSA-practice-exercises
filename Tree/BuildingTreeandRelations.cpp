#include <iostream>
using namespace std;

const int MAX_ID = 1000;

class Node
{
public:
    int data;
    Node* left;
    Node* right;
    Node* parent;
};

class BinaryTree
{
public:
    Node* root;
    Node* employees[MAX_ID + 1];

    BinaryTree()
    {
        root = NULL;

        for(int i = 0; i <= MAX_ID; i++)
        {
            employees[i] = NULL;
        }
    }
    Node* getNode(int id)
    {
        if(employees[id] == NULL)
        {
            Node* newNode = new Node;

            newNode->data = id;
            newNode->left = NULL;
            newNode->right = NULL;
            newNode->parent = NULL;

            employees[id] = newNode;
        }

        return employees[id];
    }

    void build(int manager,int employee,char side)
    {
        Node*mNode = getNode(manager);
        Node*eNode = getNode(employee);

        if(side == 'L')
        {
            mNode->left = eNode;
        }
        else if(side == 'R')
        {
            mNode->right = eNode;
        }

        eNode->parent = mNode;

    }

    //printing levels
    void printLevels(){
        if(root == NULL){
            return;
        }

        Node*queue[MAX_ID + 1];

        int front = 0 ,rear = 0;
        queue[rear++] = root;

        int level=0;
        while(front<rear){
            int levelSize = rear - front;
            cout <<"Level "<<level<<" : ";
            for(int i = 0; i < levelSize; i++)
            {
                Node* current = queue[front++];

                cout << current->data << " ";

                if(current->left != NULL)
                {
                    queue[rear++] = current->left;
                }

                if(current->right != NULL)
                {
                    queue[rear++] = current->right;
                }
            }

            cout << endl;
            level++;
        }

        cout << "Height " << level - 1 << endl;
     }

     void printLeaves(){
        cout << "No one under them: ";
        for(int i = 1; i <= MAX_ID; i++)
        {
            if(employees[i] != NULL){
                if(employees[i]->left == NULL && employees[i]->right == NULL){
                    cout<<employees[i]->data << " ";
                }
            }
        }
        cout<<endl;
     }

    void printEmployeeInfo(int id)
    {
        Node* current = employees[id];

        if(current == NULL)
        {
            cout << "Employee not found" << endl;
            return;
        }

        // Store the path from employee to CEO
        Node* path[MAX_ID + 1];
        int count = 0;

        while(current != NULL)
        {
            path[count++] = current;
            current = current->parent; //going backwards
        }

        cout << "For " << id << ": chain ";

        //print in reverse
        for(int i = count -1 ; i>=0 ; i--)
        {
            cout<< path[i]->data<<" ";
        }
        //finding colleague
        Node* employee = employees[id];
        Node* parent = employee->parent;

        cout << ", colleague ";

        if(parent == NULL)
        {
            cout << "None";
        }
        else if(parent->left == employee && parent->right != NULL){
            cout << parent->right->data;
        }
        else if(parent->right == employee && parent->left != NULL)
        {
            cout << parent->left->data;
        }
        else
        {
            cout << "None";
        }
        cout <<endl;
    }

    
};

int main()
{
    BinaryTree tree;

    tree.root = tree.getNode(1);

    int n = 9;

    cout << "Enter manager, employee and side (L/R):" << endl;

    for(int i = 0; i < n; i++)
    {
        int manager, employee;
        char side;

        cin >> manager >> employee >> side;

        tree.build(manager, employee, side);
    }

    tree.printLevels();

    tree.printLeaves();

    tree.printEmployeeInfo(10);
    tree.printEmployeeInfo(5);

    return 0;
}