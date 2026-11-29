/*
Question # 04
Scenario: You need to verify if an AVL tree implementation is truly maintaining its balance
property after a series of complex operations. Lab Task:
1. Implement a Queue class using a linked list as shown in the source.
2. Write a printLevelOrder(Node* root) function that uses this queue to traverse the tree
breadth-first.


3. Task: Perform five insertions and two deletions, then use your printLevelOrder function to
output the tree. The output must prove that the height difference between any two subtrees
remains &lt;1.
*/


#include <iostream>
#include <algorithm>
using namespace std;

// Linked List Node for Queue
class QueueNode
{
    public:
        Node* data;
        QueueNode* next;

        QueueNode(Node* value)
        {
            data = value;
            next = NULL;
        }
};

// Queue implemented using Linked List
class Queue
{
    private:
        QueueNode* front;
        QueueNode* rear;

    public:
        Queue()
        {
            front = NULL;
            rear = NULL;
        }

        bool isEmpty()
        {
            return front == NULL;
        }

        void enqueue(Node* value)
        {
            QueueNode* newNode = new QueueNode(value);

            if (isEmpty())
            {
                front = newNode;
                rear = newNode;
            }
            else
            {
                rear->next = newNode;
                rear = newNode;
            }
        }

        Node* dequeue()
        {
            if (isEmpty())
                return NULL;

            QueueNode* temp = front;
            Node* value = temp->data;

            front = front->next;

            if (front == NULL)
                rear = NULL;

            delete temp;
            return value;
        }

        ~Queue()
        {
            while (!isEmpty())
                dequeue();
        }
};

// AVL Tree Node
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
            Node* T2 = x->right;

            x->right = y;
            y->left = T2;

            y->height = 1 + max(getHeight(y->left),getHeight(y->right));
            x->height = 1 + max(getHeight(x->left), getHeight(x->right));

            return x;
        }

        Node* leftRotate(Node* x)
        {
            Node* y = x->right;
            Node* T2 = y->left;

            y->left = x;
            x->right = T2;

            x->height = 1 + max(getHeight(x->left),getHeight(x->right));
            y->height = 1 + max(getHeight(y->left), getHeight(y->right));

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

            int balance = getBalance(node);

            // LL
            if (balance > 1 && value < node->left->data)
                return rightRotate(node);

            // RR
            if (balance < -1 && value > node->right->data)
                return leftRotate(node);

            // LR
            if (balance > 1 && value > node->left->data)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            // RL
            if (balance < -1 && value < node->right->data)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }

            return node;
        }

        Node* findMinimum(Node* node)
        {
            while (node->left != NULL)
                node = node->left;

            return node;
        }

        Node* deleteNode(Node* node, int value)
        {
            // Normal BST deletion
            if (node == NULL)
                return NULL;

            if (value < node->data)
                node->left = deleteNode(node->left, value);

            else if (value > node->data)
                node->right = deleteNode(node->right, value);

            else
            {
                // Node has no child or one child
                if (node->left == NULL || node->right == NULL)
                {
                    Node* temp;

                    if (node->left != NULL)
                        temp = node->left;
                    else
                        temp = node->right;

                    delete node;
                    return temp;
                }

                // Node has two children
                Node* temp = findMinimum(node->right);

                node->data = temp->data;

                node->right = deleteNode(node->right, temp->data);
            }

            // Update height
            node->height = 1 + max(getHeight(node->left), getHeight(node->right));
            int balance = getBalance(node);

            // LL
            if (balance > 1 && getBalance(node->left) >= 0)
                return rightRotate(node);

            // LR
            if (balance > 1 && getBalance(node->left) < 0)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            // RR
            if (balance < -1 && getBalance(node->right) <= 0)
                return leftRotate(node);

            // RL
            if (balance < -1 && getBalance(node->right) > 0)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }

            return node;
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

        // Breadth-First Search using our Queue
        void printLevelOrder()
        {
            if (root == NULL)
            {
                cout << "Tree is empty." << endl;
                return;
            }

            Queue q;

            q.enqueue(root);

            cout << "Level Order: ";

            while (!q.isEmpty())
            {
                Node* current = q.dequeue();

                cout << current->data << " ";

                if (current->left != NULL)
                    q.enqueue(current->left);

                if (current->right != NULL)
                    q.enqueue(current->right);
            }

            cout << endl;
        }

        void showRoot()
        {
            if (root != NULL)
                cout << "Root: " << root->data << endl;
        }
};

int main()
{
    AVL tree;

    // Five insertions
    cout << "Inserting five values:" << endl;

    tree.insert(10);
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);

    cout << "After insertions:" << endl;
    tree.printLevelOrder();

    // Two deletions
    cout << endl << "Deleting two values:" << endl;

    tree.remove(10);
    tree.remove(30);

    cout << "After deletions:" << endl;
    tree.printLevelOrder();

    tree.showRoot();

    return 0;
}
