/*
Task 8: Two Branch Customers
A shop has two branches. Each branch keeps its customer IDs in its own tree (smaller left,
bigger right). The owner wants to compare them.
1. Print the IDs that visit both branches, smallest to largest, without sorting anything.
2. Print the IDs only in Branch A and the IDs only in Branch B, smallest to largest.
3. Print the height of each tree.
4. Print whether the two trees have the same shape, ignoring the ID values.
Branch A input: 40 20 60 10 30 50 70. Branch B input: 30 20 55 10 40 60 75.
Output:
Both: 10 20 30 40 60
Only A: 50 70
Only B: 55 75
Height A is 2, height B is 3
Same shape: No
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

        // Inorder traversal
        void inorder(Node* root, int arr[], int& index)
        {
            if (root == NULL)
                return;

            inorder(root->left, arr, index);

            arr[index] = root->data;
            index++;

            inorder(root->right, arr, index);
        }

        // Height calculation
        int height(Node* root)
        {
            if (root == NULL)
                return -1;

            int leftHeight = height(root->left);
            int rightHeight = height(root->right);

            if (leftHeight > rightHeight)
                return leftHeight + 1;

            return rightHeight + 1;
        }

        // Same shape comparison
        bool sameShape(Node* root1, Node* root2)
        {
            if (root1 == NULL && root2 == NULL)
                return true;

            if (root1 == NULL || root2 == NULL)
                return false;

            return sameShape(root1->left, root2->left) &&
                sameShape(root1->right, root2->right);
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

        void inorder(int arr[], int& index)
        {
            inorder(root, arr, index);
        }

        int getHeight()
        {
            return height(root);
        }
        bool isSameShape(BST& other)
        {
            return sameShape(root, other.root);
        }
};

// Compare two BST objects
void compareTrees(BST& treeA, BST& treeB)
{
    int arrA[100];
    int arrB[100];

    int n = 0, m = 0;

    treeA.inorder(arrA, n);
    treeB.inorder(arrB, m);

    int i = 0, j = 0;

    // Common elements
    cout << "Both: ";

    while (i < n && j < m)
    {
        if (arrA[i] == arrB[j])
        {
            cout << arrA[i] << " ";
            i++;
            j++;
        }
        else if (arrA[i] < arrB[j])
            i++;
        else
            j++;
    }

    cout << endl;

    // Only A
    i = 0;
    j = 0;

    cout << "Only A: ";

    while (i < n && j < m)
    {
        if (arrA[i] == arrB[j])
        {
            i++;
            j++;
        }
        else if (arrA[i] < arrB[j])
        {
            cout << arrA[i] << " ";
            i++;
        }
        else
            j++;
    }

    while (i < n)
    {
        cout << arrA[i] << " ";
        i++;
    }

    cout << endl;

    // Only B
    i = 0;
    j = 0;

    cout << "Only B: ";

    while (i < n && j < m)
    {
        if (arrA[i] == arrB[j])
        {
            i++;
            j++;
        }
        else if (arrA[i] < arrB[j])
            i++;
        else
        {
            cout << arrB[j] << " ";
            j++;
        }
    }

    while (j < m)
    {
        cout << arrB[j] << " ";
        j++;
    }

    cout << endl;
}

int main()
{
    // Create two BST objects
    BST treeA;
    BST treeB;

    int A[] = {40, 20, 60, 10, 30, 50, 70};
    int B[] = {30, 20, 55, 10, 40, 60, 75};

    // Insert values into Branch A
    for (int i = 0; i < 7; i++)
        treeA.insert(A[i]);

    // Insert values into Branch B
    for (int i = 0; i < 7; i++)
        treeB.insert(B[i]);

    // Compare both trees
    compareTrees(treeA, treeB);

    // Print heights
    cout << "Height A is " << treeA.getHeight() << endl;
    cout << "Height B is " << treeB.getHeight() << endl;

    // Check same shape
    if (treeA.isSameShape(treeB))
        cout << "Same shape: Yes" << endl;
    else
        cout << "Same shape: No" << endl;

    return 0;
}
