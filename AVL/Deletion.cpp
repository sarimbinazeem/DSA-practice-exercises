/*
Scenario: An administrator is deleting old records from a balanced AVL-indexed database. Standard
deletion can leave the tree unbalanced . Lab Task:
1. Implement the deleteNode function which first performs a standard BST delete .
2. Lab Challenge: After the deletion, your code must update the height of the current node and
calculate the balance factor using getBalance(root) .
3. Implement the logic to check for all four rotation cases (LL, LR, RR, RL) specifically within
the deletion function to restore the AVL property .
*/


#include <iostream>
#include <algorithm>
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

class AVL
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

        Node* rightRotate(Node* y)
        {
            Node* x = y->left;
            Node* temp = x->right;

            x->right = y;
            y->left = temp;

            y->height = 1 + max(getHeight(y->left), getHeight(y->right));
            x->height = 1 + max(getHeight(x->left), getHeight(x->right));

            return x;
        }

        Node* leftRotate(Node* x)
        {
            Node* y = x->right;
            Node* temp = y->left;

            y->left = x;
            x->right = temp;

            x->height = 1 + max(getHeight(x->left), getHeight(x->right));
            y->height = 1 + max(getHeight(y->left), getHeight(y->right));

            return y;
        }

        Node* findMinimum(Node* node)
        {
            while (node->left != NULL)
                node = node->left;

            return node;
        }

        // Standard BST insertion to create the AVL tree
        Node* insert(Node* node, int value)
        {
            if (node == NULL)
                return new Node(value);

            if (value < node->data)
                node->left = insert(node->left, value);
            else if (value > node->data)
                node->right = insert(node->right, value);
            else
                return node;

            node->height = 1 + max(getHeight(node->left), getHeight(node->right));

            int balance = getBalance(node);

            if (balance > 1 && value < node->left->data)
                return rightRotate(node);

            if (balance < -1 && value > node->right->data)
                return leftRotate(node);

            if (balance > 1 && value > node->left->data)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            if (balance < -1 && value < node->right->data)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }

            return node;
        }

        // AVL deletion with all four rotation cases
        Node* deleteNode(Node* node, int value)
        {
            // Standard BST deletion
            if (node == NULL)
                return NULL;

            if (value < node->data)
                node->left = deleteNode(node->left, value);

            else if (value > node->data)
                node->right = deleteNode(node->right, value);

            else
            {
                // No child or one child
                if (node->left == NULL || node->right == NULL)
                {
                    Node* temp;

                    if (node->left != NULL)
                        temp = node->left;
                    else
                        temp = node->right;

                    if (temp == NULL)
                    {
                        delete node;
                        return NULL;
                    }
                    else
                    {
                        Node* oldNode = node;
                        node = temp;
                        delete oldNode;
                    }
                }
                // Two children
                else
                {
                    Node* temp = findMinimum(node->right);

                    node->data = temp->data;

                    node->right = deleteNode(node->right, temp->data);
                }
            }

            if (node == NULL)
                return NULL;

            // Update height
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));

            // Calculate balance factor
            int balance = getBalance(node);

            // LL Case
            if (balance > 1 && getBalance(node->left) >= 0)
                return rightRotate(node);

            // LR Case
            if (balance > 1 && getBalance(node->left) < 0)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            // RR Case
            if (balance < -1 && getBalance(node->right) <= 0)
                return leftRotate(node);

            // RL Case
            if (balance < -1 && getBalance(node->right) > 0)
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
        AVL()
        {
            root = NULL;
        }

        void insert(int value)
        {
            root = insert(root, value);
        }

        void remove(int value)
        {
            root = deleteNode(root, value);
        }

        void display()
        {
            cout << "Inorder: ";
            inorder(root);
            cout << endl;
        }
};

int main()
{
    AVL tree;

    // Insert records
    int values[] = {30, 20, 40, 10, 25, 35, 50, 5};

    cout << "Inserting records: ";
    for (int i = 0; i < 8; i++)
    {
        tree.insert(values[i]);
        cout << values[i] << " ";
    }

    cout << "\n\nBefore deletion:\n";
    tree.display();

    // Delete two records
    cout << "\nDeleting record 5...\n";
    tree.remove(5);

    cout << "Deleting record 40...\n";
    tree.remove(40);

    cout << "\nAfter deletion and rebalancing:\n";
    tree.display();

    return 0;
}
