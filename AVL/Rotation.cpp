/*
Scenario: You are developing software for a temperature sensor that inserts data every second.
Sometimes the data arrives in strictly increasing or decreasing order, which would normally create a
&quot;tall and skinny&quot; tree. Lab Task:
1. Implement the leftRotate and rightRotate functions as defined in the source.
2. Create a test script that inserts the sequence {30, 35, 45} and {13, 10, 5}.
3. Your code must detect the specific imbalance (Right-Right or Left-Left) and automatically
call the correct rotation function to return a balanced root.
*/


#include <iostream>
using namespace std;

class Node
{
    public:
        int data;
        Node* left;
        Node* right;
        int height;

        Node(int value)
        {
            data = value;
            left = NULL;
            right = NULL;
            height = 0;
        }
};

class BST
{
    private:
        Node* root;

        int getHeight(Node* node)
        {
            if (node == NULL)
                return -1;

            return node->height;
        }

        int getBalance(Node* node)
        {
            if (node == NULL)
                return 0;

            return getHeight(node->left) - getHeight(node->right);
        }

        // Right rotation ( LL )
        Node* rightRotate(Node* y)
        {
            Node* x = y->left;
            Node* T2 = x->right;

            x->right = y;
            y->left = T2;

            // Update heights
            y->height = 1 + max(getHeight(y->left), getHeight(y->right));
            x->height = 1 + max(getHeight(x->left), getHeight(x->right));

            return x;
        }

        // Left rotation (RR)
        Node* leftRotate(Node* x)
        {
            Node* y = x->right;
            Node* T2 = y->left;

            y->left = x;
            x->right = T2;

            // Update heights
            y->height = 1 + max(getHeight(y->left), getHeight(y->right));
            x->height = 1 + max(getHeight(x->left), getHeight(x->right));

            return y;
        }

        Node* insert(Node* node, int value)
        {
            // Normal BST insertion
            if (node == NULL)
                return new Node(value);

            if (value < node->data)
                node->left = insert(node->left, value);

            else if (value > node->data)
                node->right = insert(node->right, value);

            else
                return node;

            // Update height
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));

            // Check balance factor
            int balance = getBalance(node);

            // RR Case: Left Rotation
            if (balance < -1 && value > node->right->data)
            {
                cout << "Right-Right imbalance at " << node->data << endl;
                cout << "Applying Left Rotation" << endl;
                return leftRotate(node);
            }

            // LL Case: Right ROtate
            if (balance > 1 && value < node->left->data)
            {
                cout << "Left-Left imbalance at " << node->data << endl;
                cout << "Applying Right Rotation" << endl;
                return rightRotate(node);
            }

            return node;
        }

        void inorder(Node* node)
        {
            if (node == NULL)
                return;

            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }

    public:
        BST()
        {
            root = NULL;
        }

        void insert(int value)
        {
            root = insert(root, value);
        }

        void display()
        {
            inorder(root);
            cout << endl;
        }
};

int main()
{
    BST tree1;

    cout << "Sequence 1: 30, 35, 45" << endl;

    tree1.insert(30);
    tree1.insert(35);
    tree1.insert(45);

    cout << "Balanced tree (Inorder): ";
    tree1.display();

    cout << endl;

    BST tree2;

    cout << "Sequence 2: 13, 10, 5" << endl;

    tree2.insert(13);
    tree2.insert(10);
    tree2.insert(5);

    cout << "Balanced tree (Inorder): ";
    tree2.display();

    return 0;
}
