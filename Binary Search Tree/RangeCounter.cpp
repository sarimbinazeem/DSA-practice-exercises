/*
Task 9: Sales Range Report
A shop stores the amount of each sale in a tree (smaller left, bigger right). The boss gives two
amounts, a low and a high, and wants every sale between them, including both ends.
1. Print the amounts in range from smallest to largest, and how many there are.
2. Print how many nodes your program looked at. If a whole left or right side cannot
contain any amount in range, you must skip that side and not look at its nodes.
3. Print how many nodes the tree has, so the boss can see how much work you saved.
Tree input: 500 300 800 200 400 700 900 100 250 350 450 600.
Output
for range 350 to 700: 350 400 450 500 600 700, count 6, looked at 8 of 12 nodes.
For range 610 to 650: no amounts, count 0, looked at 4 of 12 nodes.
*/


#include <iostream>
using namespace std;

struct Node
{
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

class BST
{
    private:    
        Node* root;
        int totalNodes;

        // Insertion helper
        Node* insert(Node* root, int value)
        {
            if (root == NULL)
            {
                totalNodes++;
                return new Node(value);
            }

            if (value < root->data)
                root->left = insert(root->left, value);

            else if (value > root->data)
                root->right = insert(root->right, value);

            return root;
        }

        void rangeSearch(Node* root, int low, int high, int& count, int& looked)
        {
            if (root == NULL)
                return;

            // We looked at this node
            looked++;

            if (root->data < low)
            {
                rangeSearch(root->right, low, high, count, looked);
            }

            else if (root->data > high)
            {
                rangeSearch(root->left, low, high, count, looked);
            }
            else
            {
                // Inorder: Left -> Root -> Right
                rangeSearch(root->left, low, high, count, looked);

                cout << root->data << " ";
                count++;

                rangeSearch(root->right, low, high, count, looked);
            }
        }

    public:

        BST()
        {
            root = NULL;
            totalNodes = 0;
        }

        // Public insertion
        void insert(int value)
        {
            root = insert(root, value);
        }

        // Public range search
        void rangeSearch(int low, int high)
        {
            int count = 0;
            int looked = 0;

            if (low > high)
            {
                cout << "Invalid range" << endl;
                return;
            }

            cout << "Range " << low << " to " << high << ": ";

            rangeSearch(root, low, high, count, looked);

            if (count == 0)
                cout << "No amounts";

            cout << endl;

            cout << "Count: " << count << endl;

            cout << "Looked at " << looked << " of " << totalNodes << " nodes." << endl;
        }
};

int main()
{
    BST tree;

    int values[] = {500, 300, 800, 200, 400, 700,900, 100, 250, 350, 450, 600};
    int n = 12;

    for (int i = 0; i < n; i++)
    {
        tree.insert(values[i]);
    }

    tree.rangeSearch(350, 700);
    cout << endl;

    tree.rangeSearch(610, 650);

    return 0;
}
