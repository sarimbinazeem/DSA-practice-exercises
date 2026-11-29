/*
Task 6: Fake Record Detector
A clerk typed student IDs into a record tree. The tree must follow one rule everywhere: every ID
on the left side of a student is smaller, every ID on the right side is bigger, and no ID repeats.
You get the tree as lines (parent child side) and must decide if the clerk made a mistake.

1. Print Valid or Invalid.
2. If invalid, check students root first, then the left side, then the right side, and print the
first ID that breaks the rule.
3. For that ID, print the ancestor it disagrees with.
Tree 1:
20 10 L
20 30 R
10 5 L
10 25 R
30 35 R
Tree 2:
40 20 L
40 60 R
20 30 R
60 50 L
60 70 R
Output: Tree 1: Invalid, first wrong ID 25, it disagrees with 20. Tree 2: Valid.

*/


#include <iostream>
#include <climits>
using namespace std;

const int MAX_ID = 1000;

class Node
{
    public:
        int data;
        Node* left;
        Node* right;
};

class BST
{
    public:
        Node* root;
        Node* students[MAX_ID + 1];

        BST()
        {
            root = NULL;

            for(int i = 0; i <= MAX_ID; i++)
            {
                students[i] = NULL;
            }
        }

        Node* getNode(int id)
        {
            if(students[id] == NULL)
            {
                Node* newNode = new Node;

                newNode->data = id;
                newNode->left = NULL;
                newNode->right = NULL;

                students[id] = newNode;
            }

            return students[id];
        }

        void build(int parent, int child, char side)
        {
            Node* pNode = getNode(parent);
            Node* cNode = getNode(child);

            if(side == 'L')
            {
                pNode->left = cNode;
            }
            else if(side == 'R')
            {
                pNode->right = cNode;
            }
        }

        bool validate(Node* root,long long minValue,long long maxValue,int minAncestor,int maxAncestor,int &wrongID,int &wrongAncestor)
        {
            if(root == NULL)
            {
                return true;
            }

            // Check current node first
            if(root->data <= minValue)
            {
                wrongID = root->data;
                wrongAncestor = minAncestor;
                return false;
            }

            if(root->data >= maxValue)
            {
                wrongID = root->data;
                wrongAncestor = maxAncestor;
                return false;
            }

            // Check left subtree first (AND NOW IT BECOMES A RANGE)
            if(!validate(root->left,minValue, root->data,minAncestor, root->data,wrongID,wrongAncestor))
            {
                return false;
            }

            // Check right subtree
            if(!validate(root->right,root->data,maxValue,root->data,maxAncestor,wrongID,wrongAncestor))
            {
                return false;
            }

            return true;
        }
};

int main()
{
    // Tree 1
    BST tree1;

    tree1.root = tree1.getNode(20);

    tree1.build(20, 10, 'L');
    tree1.build(20, 30, 'R');
    tree1.build(10, 5, 'L');
    tree1.build(10, 25, 'R');
    tree1.build(30, 35, 'R');

    int wrongID = -1;
    int wrongAncestor = -1;

    bool valid = tree1.validate(tree1.root,LLONG_MIN,LLONG_MAX,-1,-1,wrongID,wrongAncestor
    );

    cout << "Tree 1: ";

    if(valid)
    {
        cout << "Valid" << endl;
    }
    else
    {
        cout << "Invalid" << endl;
        cout << "First wrong ID: " << wrongID << endl;
        cout << "It disagrees with " << wrongAncestor << endl;
    }

    // Tree 2
    BST tree2;

    tree2.root = tree2.getNode(40);

    tree2.build(40, 20, 'L');
    tree2.build(40, 60, 'R');
    tree2.build(20, 30, 'R');
    tree2.build(60, 50, 'L');
    tree2.build(60, 70, 'R');

    wrongID = -1;
    wrongAncestor = -1;

    valid = tree2.validate(tree2.root,LLONG_MIN,LLONG_MAX,-1,-1,wrongID,wrongAncestor
    );

    cout << "\nTree 2: ";

    if(valid)
    {
        cout << "Valid" << endl;
    }
    else
    {
        cout << "Invalid" << endl;
        cout << "First wrong ID: " << wrongID << endl;
        cout << "It disagrees with " << wrongAncestor << endl;
    }

    return 0;
}
