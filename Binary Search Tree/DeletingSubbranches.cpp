/*
Task 3: Warehouse Clean-up
A warehouse keeps product codes in a tree. Expired codes are removed one by one. If a
removed code has two sub-branches, the next bigger code in the tree takes its place.
1. Remove each given code. For each one print what happened: no sub-branch, one sub-
branch, or two sub-branches (and which code took its place). If the code is not in the
tree print Code not found.
2. After all removals print the remaining codes, root first, then left side, then right side.
3. Print the tree height and how many removals of each kind happened.
Tree input: 50 30 70 20 40 60 80 35 45 65. Remove: 20 70 30 50 99.
Output:
20 no sub-branch
70 two sub-branches, replaced by 80
30 one sub-branch
50 two sub-branches, replaced by 60
99 Code not found
Remaining: 60 40 35 45 80 65
Height 2
Kinds: none 1, one 1, two 2
*/
#include <iostream>
using namespace std;

class Node
{
public:
    Node* left;
    Node* right;
    int data;
};

class BST
{
public:
    Node* root;

    BST()
    {
        root = NULL;
    }

    Node* insert(int value, Node* root)
    {
        if(root == NULL)
        {
            Node* newNode = new Node;

            newNode->data = value;
            newNode->left = NULL;
            newNode->right = NULL;

            return newNode;
        }

        if(value < root->data)
        {
            root->left = insert(value, root->left);
        }
        else if(value > root->data)
        {
            root->right = insert(value, root->right);
        }

        return root;
    }

    //successro logic
    Node* findMin(Node* root)
    {
        while(root != NULL && root->left != NULL)
        {
            root = root->left;
        }

        return root;
    } 

    Node* deleteMin(Node* root)
    {
        if(root->left == NULL)
        {
            Node* temp = root->right;
            delete root;
            return temp;
        }

        root->left = deleteMin(root->left);

        return root;
    }

    Node* remove(Node* root, int key, int &kind, int &replacement)
    {
        if(root == NULL)
        {
            return NULL;
        }

        if(key < root->data)
        {
            root->left = remove(root->left, key, kind, replacement);
        }
        else if(key > root->data)
        {
            root->right = remove(root->right, key, kind, replacement);
        }
        else
        {
            // No sub-branch
            if(root->left == NULL && root->right == NULL)
            {
                kind = 0;

                delete root;
                return NULL;
            }

            // One sub-branch: right child
            else if(root->left == NULL)
            {
                kind = 1;

                Node* temp = root->right;
                delete root;

                return temp;
            }

            // One sub-branch: left child
            else if(root->right == NULL)
            {
                kind = 1;

                Node* temp = root->left;
                delete root;

                return temp;
            }

            // Two sub-branches
            else
            {
                kind = 2;

                Node* successor = findMin(root->right);

                replacement = successor->data;

                root->data = successor->data;

                 root->right = deleteMin(root->right);
            }
        }

        return root;
    }


    void preorder(Node* root)
    {
        if(root == NULL)
        {
            return;
        }

        cout << root->data << " ";

        preorder(root->left);
        preorder(root->right);
    }

    int height(Node* root)
    {
        if(root == NULL)
        {
            return -1;
        }

        int leftHeight = height(root->left);
        int rightHeight = height(root->right);

        if(leftHeight > rightHeight)
        {
            return leftHeight + 1;
        }
        else
        {
            return rightHeight + 1;
        }
    }
    
};

int main()
{
    BST tree;

    int tokens[] = {50, 30, 70, 20, 40, 60, 80, 35, 45, 65};
    int n = 10;

    int removals[] = {20, 70, 30, 50, 99};
    int r = 5;

    // Build original BST
    for(int i = 0; i < n; i++)
    {
        tree.root = tree.insert(tokens[i], tree.root);
    }

    int noneCount = 0;
    int oneCount = 0;
    int twoCount = 0;

    // Perform deletions
    for(int i = 0; i < r; i++)
    {
        int kind = -1;
        int replacement = -1;

        tree.root = tree.remove(tree.root, removals[i], kind, replacement );

        if(kind == -1)
        {
            cout << removals[i] << " Code not found" << endl;
        }
        else if(kind == 0)
        {
            noneCount++;
            cout << removals[i] << " no sub-branch" << endl;
        }
        else if(kind == 1)
        {
            oneCount++;
            cout << removals[i] << " one sub-branch" << endl;
        }
        else if(kind == 2)
        {
            twoCount++;

            cout << removals[i] << " two sub-branches, replaced by " << replacement << endl;
        }
    }

    // Print remaining tree
    cout << "\nRemaining: ";
    tree.preorder(tree.root);

    // Print height
    cout << "\nHeight " << tree.height(tree.root);

    // Print deletion counts
    cout << "\nKinds: none " << noneCount;
    cout << ", one " << oneCount;
    cout << ", two " << twoCount;

    return 0;
}