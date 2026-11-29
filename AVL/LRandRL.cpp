/*
Scenario: You are building a digital dictionary. Inserting certain word combinations creates a
&quot;double imbalance&quot; where a node&#39;s child is heavy on the opposite side of the parent&#39;s imbalance.
Lab Task:
1. Implement the insert function to handle the Left-Right (LR) and Right-Left (RL) cases.
2. Using the manual’s logic, write code that first performs a rotation on the child node and then
a second rotation on the original unbalanced node.
3. Verify the balance by inserting the sequence {13, 10, 11} and ensure the final root is 11.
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

            // Find balance factor
            int balance = getBalance(node);

            // LL Case
            if (balance > 1 && value < node->left->data)
                return rightRotate(node);

            // RR Case
            if (balance < -1 && value > node->right->data)
                return leftRotate(node);

            // LR Case
            if (balance > 1 && value > node->left->data)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            // RL Case
            if (balance < -1 && value < node->right->data)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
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
