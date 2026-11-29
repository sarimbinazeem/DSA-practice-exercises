/*
Task 4: Company Chart
In a company every manager has at most two direct reports, a left one and a right one.
Employee 1 is the CEO. The chart is given as lines (manager employee side).
1 2 L
1 3 R
2 4 L
2 5 R
3 6 R
5 7 L
6 8 L
6 9 R
8 10 L

1. Build the chart. Print how many levels it has and who stands at each level (CEO is level
0).
2. Print all employees who have nobody under them.
3. For a given employee print the chain from the CEO down to that employee, and the
colleague who reports to the same manager (print None if no one).
Output:
Level 0: 1
Level 1: 2 3
Level 2: 4 5 6
Level 3: 7 8 9
Level 4: 10
Height 4
No one under them: 4 7 9 10
For 10: chain 1 3 6 8 10, colleague None
For 5: chain 1 2 5, colleague 4
*/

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