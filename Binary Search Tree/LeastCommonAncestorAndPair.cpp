/*
Task 10: Closest Common Boss
In a company, employee IDs are stored in a tree: the founder is the root, a smaller ID goes left,
a bigger ID goes right. For two given IDs, HR wants to know who is their closest common boss
and how far apart they are.
1. If any of the two IDs is not in the company, print Employee not found and stop.
2. Print the closest boss who is above both employees. If one employee is above the other,
that employee is the answer.
3. Print the distance between the two employees, counted as the number of steps (edges)
on the path joining them through the tree.
Tree input: 50 30 70 20 40 60 80 35 45.
Output:
(35, 45): boss 40, distance 2
(20, 60): boss 50, distance 4
(30, 35): boss 30, distance 2
(35, 99): Employee not found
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

        // Insert helper
        Node* insert(Node* root, int value)
        {
            if (root == NULL)
                return new Node(value);

            if (value < root->data)
                root->left = insert(root->left, value);

            else if (value > root->data)
                root->right = insert(root->right, value);

            return root;
        }

        // Search for an employee
        bool search(Node* root, int value)
        {
            if (root == NULL)
                return false;

            if (root->data == value)
                return true;

            if (value < root->data)
                return search(root->left, value);

            return search(root->right, value);
        }

        // Find Lowest Common Ancestor
        Node* findLCA(Node* root, int a, int b)
        {
            if (root == NULL)
                return NULL;

            // Both employees are on the left
            if (a < root->data && b < root->data)
                return findLCA(root->left, a, b);

            // Both employees are on the right
            if (a > root->data && b > root->data)
                return findLCA(root->right, a, b);

            // They are on different sides  Or current node is one of the employees
            return root;
        }

        // Calculate distance from current node
        int distanceFrom(Node* root, int value)
        {
            if (root == NULL)
                return -1;

            if (root->data == value)
                return 0;

            if (value < root->data)
            {
                return 1 + distanceFrom(root->left, value);
            }

            else
            {
                return 1 + distanceFrom(root->right, value);
            }
        }

    public:

        BST()
        {
            root = NULL;
        }

        // Public insertion
        void insert(int value)
        {
            root = insert(root, value);
        }

        // Find closest common boss and distance
        void findBoss(int a, int b)
        {
            // First check whether both employees exist
            if (!search(root, a) || !search(root, b))
            {
                cout << "(" << a << ", " << b<< "): Employee not found" << endl;
                return;
            }

            // Find common boss
            Node* boss = findLCA(root, a, b);

            // Calculate distances from boss
            int d1 = distanceFrom(boss, a);
            int d2 = distanceFrom(boss, b);

            // Total distance
            int totalDistance = d1 + d2;

            cout << "(" << a << ", " << b << "): "<< "boss " << boss->data<< ", distance " << totalDistance << endl;
      }
};

int main()
{
    BST tree;

    int values[] = {50, 30, 70, 20, 40, 60, 80, 35, 45};

    int n = 9;

    // Insert employees
    for (int i = 0; i < n; i++)
    {
        tree.insert(values[i]);
    }

    // Test employee pairs
    tree.findBoss(35, 45);
    tree.findBoss(20, 60);
    tree.findBoss(30, 35);
    tree.findBoss(35, 99);

    return 0;
}
