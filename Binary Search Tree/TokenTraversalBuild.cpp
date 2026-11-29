#include <iostream>
using namespace std;

class Node{
    public:
        Node*right;
        Node*left;
        int data;
};

class BST{
    public:
        Node*root;

        BST(){
            root = nullptr;
        }

        Node* insert(int token,Node*root){
            if(root == nullptr){
                Node* newNode = new Node;

                newNode->right = NULL;
                newNode->left = NULL;
                newNode->data = token;

                return newNode;
 
            }

            if(token < root->data)
            {
                root->left = insert(token,root->left);
            }
            else if(token > root->data){
                root->right = insert(token,root->right);
            }
            else
            {
                cout << "Already issued: " << token << endl;
            }

            return root;
        }

        void inOrder(Node*root){
            if(root == NULL){
                return;
            }

            inOrder(root->left);
            cout<< root->data << " ";
            inOrder(root->right);
        }

        void preorder(Node* root, int backup[], int &index)
        {
            if(root == NULL)
            {
                return;
            }

            backup[index++] = root->data;
            preorder(root->left, backup, index);
            preorder(root->right, backup, index);
        }

        bool compareTrees(Node*root1,Node*root2)
        {
            if(root1== NULL && root2==NULL){
                return true;
            }
            if(root1 == NULL || root2 == NULL)
            {
                return false;
            }

            if(root1->data != root2->data)
            {
                return false;
            }

            return compareTrees(root1->left, root2->left) && compareTrees(root1->right, root2->right);
        }
};


int main()
{
    BST tree;
    BST backupTree;

    int n;
    int tokens[100];
    int backup[100];

    cout << "Enter number of tokens: ";
    cin >> n;

    if(n <= 0 || n > 100)
    {
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter token numbers:\n";

    // Insert tokens into original BST
    for(int i = 0; i < n; i++)
    {
        cin >> tokens[i];

        tree.root = tree.insert(tokens[i], tree.root);
    }

    // Print calling list
    cout << "\nCalling list: ";
    tree.inOrder(tree.root);

    // Generate backup using Preorder
    int index = 0;

    tree.preorder(tree.root, backup, index);

    cout << "\nBackup list: ";

    for(int i = 0; i < index; i++)
    {
        cout << backup[i] << " ";
    }

    // Build second BST using backup list
    for(int i = 0; i < index; i++)
    {
        backupTree.root = backupTree.insert(backup[i], backupTree.root);
    }

    // Compare both trees
    if(tree.compareTrees(tree.root, backupTree.root))
    {
        cout << "\nBackup is safe";
    }
    else
    {
        cout << "\nBackup is wrong";
    }

    return 0;
}
