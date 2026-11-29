
#include <iostream>
using namespace std;

class Node
{
    public:
        int data;
        Node* left;
        Node* right;

        Node(int value)
        {
            data = value;
            left = NULL;
            right = NULL;
        }
};

class BinaryTree
{
    public:
        Node* root;

        BinaryTree()
        {
            root = NULL;
        }

        Node* findNode(Node* root, int value)
        {
            if(root == NULL)
                return NULL;

            if(root->data == value)
                return root;

            Node* found = findNode(root->left, value);

            if(found != NULL)
                return found;

            return findNode(root->right, value);
        }

        void build(int parent, int child, char side)
        {
            if(root == NULL)
                root = new Node(parent);

            Node* p = findNode(root, parent);

            if(p == NULL)
                return;

            Node* c = new Node(child);

            if(side == 'L')
                p->left = c;
            else if(side == 'R')
                p->right = c;
        }

        // Part 1: Check Full Binary Tree
        bool isFull(Node* root)
        {
            if(root == NULL)
                return true;

            if(root->left == NULL && root->right == NULL)
                return true;

            if(root->left != NULL && root->right != NULL)
                return isFull(root->left) && isFull(root->right);

            return false;
        }

        // Count total nodes
        int countNodes(Node* root)
        {
            if(root == NULL)
                return 0;

            return 1 + countNodes(root->left) + countNodes(root->right);
        }

        // Check Complete/Neat Binary Tree
        bool isNeat(Node* root, int index, int total)
        {
            if(root == NULL)
                return true;

            if(index >= total)
                return false;

            return isNeat(root->left, 2 * index + 1, total) &&
                isNeat(root->right, 2 * index + 2, total);
        }

        // Part 3: Print nodes with exactly one child
        void freePass(Node* root)
        {
            if(root == NULL)
                return;

            if((root->left == NULL && root->right != NULL) ||
            (root->left != NULL && root->right == NULL))
            {
                cout << root->data << " ";
            }

            freePass(root->left);
            freePass(root->right);
        }

        void display()
        {
            int total = countNodes(root);

            cout << "Full: " << (isFull(root) ? "Yes" : "No") << endl;
            cout << "Neat: " << (isNeat(root, 0, total) ? "Yes" : "No") << endl;
            cout << "Free pass: ";

            bool full = true;
            printFreePass(root, full);

            if(full)
                cout << "None";

            cout << endl;
        }

        //one node child
        void printFreePass(Node* root, bool &first)
        {
            if(root == NULL)
                return;

            if((root->left == NULL && root->right != NULL) ||
            (root->left != NULL && root->right == NULL))
            {
                if(!first)
                    cout << " ";

                cout << root->data;
                first = false;
            }

            printFreePass(root->left, first);
            printFreePass(root->right, first);
        }
};

int main()
{
    // Bracket B
    BinaryTree B;

    B.build(1, 2, 'L');
    B.build(1, 3, 'R');
    B.build(2, 4, 'L');
    B.build(2, 5, 'R');
    B.build(3, 6, 'L');

    cout << "Bracket B" << endl;
    B.display();

    // Bracket C
    BinaryTree C;

    C.build(1, 2, 'L');
    C.build(1, 3, 'R');
    C.build(3, 6, 'L');
    C.build(3, 7, 'R');

    cout << "\nBracket C" << endl;
    C.display();

    // Bracket D
    BinaryTree D;

    D.build(1, 2, 'L');
    D.build(1, 3, 'R');
    D.build(2, 4, 'L');
    D.build(2, 5, 'R');
    D.build(3, 7, 'R');

    cout << "\nBracket D" << endl;
    D.display();

    return 0;
}
