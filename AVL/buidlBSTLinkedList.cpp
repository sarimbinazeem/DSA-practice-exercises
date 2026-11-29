
#include <iostream>
using namespace std;

// BST Node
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

struct ListNode
{
    int data;
    ListNode* next;

    ListNode(int value)
    {
        data = value;
        next = NULL;
    }
};

// Insert into BST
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

// Step 1: Store BST inorder values in linked list
void storeInorder(Node* root, ListNode*& head, ListNode*& tail)
{
    if (root == NULL)
        return;

    storeInorder(root->left, head, tail);

    // Create new linked list node
    ListNode* newNode = new ListNode(root->data);

    if (head == NULL)
    {
        head = newNode;
        tail = newNode;
    }
    else
    {
        tail->next = newNode;
        tail = newNode;
    }

    storeInorder(root->right, head, tail);
}

// Count linked list nodes
int countNodes(ListNode* head)
{
    int count = 0;

    while (head != NULL)
    {
        count++;
        head = head->next;
    }

    return count;
}

//Build balanced BST from linked list
Node* buildBalancedTree(ListNode*& head, int n)
{
    if (n <= 0 || head == NULL)
        return NULL;

    // Build left subtree
    Node* leftSubtree = buildBalancedTree(head, n / 2);

    // Current list node becomes root
    Node* root = new Node(head->data);

    // Move linked list pointer forward
    head = head->next;

    // Attach left subtree
    root->left = leftSubtree;

    // Build right subtree
    root->right = buildBalancedTree(head, n - n / 2 - 1);

    return root;
}

// Step 3: Balance existing BST
Node* balanceExistingBST(Node* root)
{
    ListNode* head = NULL;
    ListNode* tail = NULL;

    // Convert BST values into sorted linked list
    storeInorder(root, head, tail);

    // Count linked list nodes
    int n = countNodes(head);

    // Use a separate pointer because head moves during building
    ListNode* current = head;

    // Construct balanced BST
    Node* balancedRoot = buildBalancedTree(current, n);

    return balancedRoot;
}

// Calculate tree height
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

// Print BST inorder
void inorder(Node* root)
{
    if (root == NULL)
        return;

    inorder(root->left);

    cout << root->data << " ";

    inorder(root->right);
}

// Delete linked list
void deleteList(ListNode* head)
{
    while (head != NULL)
    {
        ListNode* temp = head;
        head = head->next;
        delete temp;
    }
}

// Delete BST
void deleteTree(Node* root)
{
    if (root == NULL)
        return;

    deleteTree(root->left);
    deleteTree(root->right);

    delete root;
}

int main()
{
    Node* root = NULL;

    int values[] = {10, 20, 30, 40, 50, 60, 70};

    int n = 7;

    // Create skewed BST
    for (int i = 0; i < n; i++)
    {
        root = insert(root, values[i]);
    }

    cout << "Before balancing:" << endl;

    cout << "Inorder: ";
    inorder(root);

    cout << endl;

    cout << "Height: " << height(root) << endl;

    // Balance the existing BST
    Node* balancedRoot = balanceExistingBST(root);

    cout << endl;

    cout << "After balancing:" << endl;

    cout << "Inorder: ";
    inorder(balancedRoot);

    cout << endl;

    cout << "Height: " << height(balancedRoot) << endl;

    // Free memory
    deleteTree(root);
    deleteTree(balancedRoot);

    return 0;
}
