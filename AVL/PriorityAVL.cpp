/*
Task 04: [20 Marks]
A university has developed an Emergency Dispatch Management System in which every
emergency request is assigned a unique numerical Priority ID. To ensure that the highest-priority
requests can be accessed efficiently, the system maintains these IDs in an AVL Tree. Each node
stores a unique Priority ID, and the tree must remain height-balanced after every insertion and
deletion. Initially, the dispatch system is empty. The administrator receives the following Priority
IDs in the given order:

45, 25, 65, 15, 35, 55, 75, 10, 20, 30, 40, 50, 60, 80, 5, 8, 7, 27, 26

The administrator then receives a request to insert the Priority ID 6, but there is a catch: this
insertion must be performed only after completing all previous insertions and ensuring that the

AVL property is maintained. After inserting 6, the system receives instructions to delete the
following Priority IDs in sequence:

80, 75, 65, 55, 45, 35

After completing all insertions and deletions, also write code for the following traversals of the
final AVL Tree:
 Inorder Traversal
 Postorder Traversal
 Preorder Traversal
 Levelorder Traversal
Perform a complete dry run of the entire sequence of operations, starting from an empty AVL
Tree. Your dry run must show the tree after every insertion and deletion, including intermediate
states before and after rotations. Clearly indicate the balance factor of every node involved in a
rotation and verify that the final tree satisfies the AVL property at every node.
Note: You are not allowed to construct a BST first and balance it only at the end. Every
insertion and deletion must maintain the AVL property immediately after the operation.
*/
#include <iostream>
using namespace std;

class Node
{
    public:
        int data;
        int height;
        Node* left;
        Node* right;

        Node(int value)
        {
            data = value;
            height = 1;
            left = NULL;
            right = NULL;
        }
        Node(){
            data = 0;
            height = 1;
            left = right = NULL;
        }
};

class AVL{
    public:
        Node* root;

        AVL()
        {
            root = NULL;
        }

        int getHeight(Node* node)
        {
            if(node == NULL)
                return 0;

            return node->height;
        }


        int getBalance(Node* node)
        {
            if(node == NULL)
                return 0;

            return getHeight(node->left) - getHeight(node->right);
        }

        Node* rightRotate(Node* y)
        {
            Node* x = y->left;
            Node* temp = x->right;

            x->right = y;
            y->left = temp;

            y->height = 1 + max(getHeight(y->left),getHeight(y->right));
            x->height = 1 + max(getHeight(x->left),getHeight(x->right));

            return x;
        }

        Node* leftRotate(Node* x)
        {
            Node* y = x->right;
            Node* temp = y->left;

            y->left = x;
            x->right = temp;

            y->height = 1 + max(getHeight(y->left),getHeight(y->right));
            x->height = 1 + max(getHeight(x->left),getHeight(x->right));

            return y;
        }   

        Node* insert(Node* node, int value)
        {
            if(node == NULL)
            {
                return new Node(value);

            }

            if(value < node->data){
                node->left = insert(node->left, value);

            }

            else if(value > node->data){
                node->right = insert(node->right, value);

            }

            else{
                return node;

            }

            node->height = 1 + max(getHeight(node->left),getHeight(node->right));

            int balance = getBalance(node);

            // LL 
            if(balance > 1 && value < node->left->data){
                return rightRotate(node);

            }
            // RR 
            if(balance < -1 && value > node->right->data){
                return leftRotate(node);

            }

            // LR 
            if(balance > 1 && value > node->left->data)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            // RL 
            if(balance < -1 && value < node->right->data)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }

            return node;
        }        
        
        //deletion
        //successor
        Node* findMin(Node* node)
        {
            Node* temp = node;

            while(temp->left != NULL){
                temp = temp->left;

            }

            return temp;
        }

        Node* deleteNode(Node* node, int value)
        {
            if(node == NULL)
                return NULL;

            // Normal BST deletion
            if(value < node->data)
            {
                node->left = deleteNode(node->left, value);
            }
            else if(value > node->data)
            {
                node->right = deleteNode(node->right, value);
            }
            else
            {
                // No child
                if(node->left == NULL && node->right == NULL){
                    delete node;
                    return NULL;
                }

                if(node->left == NULL || node->right == NULL)
                {
                    Node* temp;

                    if(node->left != NULL)
                        temp = node->left;
                    else
                        temp = node->right;

                    // One child
                    Node* oldNode = node;
                    node = temp;
                    delete oldNode;
                    
                }
                else
                {
                    // Two children: use inorder successor
                    Node* temp = findMin(node->right);
                    node->data = temp->data;
                    node->right = deleteNode(node->right, temp->data);
                }
            }

            if(node == NULL)
                return NULL;

            // Update height after deletion
           node->height = 1 + max(getHeight(node->left),getHeight(node->right));

            int balance = getBalance(node);

            // LL 
            if(balance > 1 && getBalance(node->left) >= 0)
                return rightRotate(node);

            // LR 
            if(balance > 1 && getBalance(node->left) < 0)
            {
                node->left = leftRotate(node->left);
                return rightRotate(node);
            }

            // RR 
            if(balance < -1 && getBalance(node->right) <= 0)
                return leftRotate(node);

            // RL 
            if(balance < -1 && getBalance(node->right) > 0)
            {
                node->right = rightRotate(node->right);
                return leftRotate(node);
            }

            return node;
        }

        void insert(int value)
        {
            root = insert(root, value);
        }

        void remove(int value)
        {
            root = deleteNode(root, value);
        }

        void inorder(Node* node)
        {
            //Left Root Right
            if(node == NULL)
                return;

            inorder(node->left);
            cout << node->data << " ";
            inorder(node->right);
        }

        void postorder(Node* node)
        {
            //  Left, Right, Root
            if(node == NULL)
                return;

            postorder(node->left);
            postorder(node->right);
            cout << node->data << " ";
        }

        void preorder(Node* node)
        {
            // Root, Left, Right
            if(node == NULL)
                return;

            cout << node->data << " ";
            preorder(node->left);
            preorder(node->right);
        }       

        void levelOrder(Node*root){
            if(root== NULL) return;

            Node *queue[100];
            int front = 0 , rear =0;
            queue[rear++] = root;
            while(front <rear ){
                Node*current = queue[front++];
                cout<< current->data<<" ";
                if (current->left) {
                    queue[rear++] = current->left;
                }
                if (current->right) {
                    queue[rear++] = current->right;
                }
            }
        }

        void display(Node* node)
        {
            if(node == NULL)
                return;

            cout << "Node: " << node->data<< " | Height: " << node->height<< " | BF: " << getBalance(node) << endl;

            display(node->left);
            display(node->right);
        }

        // Verify AVL property
        bool isAVL(Node* node)
        {
            if(node == NULL)
                return true;

            int balance = getBalance(node);

            if(balance < -1 || balance > 1)
                return false;

            return isAVL(node->left) && isAVL(node->right);
        }
};

int main()
{
    AVL tree;

    int values[] = {45, 25, 65, 15, 35, 55, 75,10, 20, 30, 40, 50, 60, 80,5, 8, 7, 27, 26};

    int n = 19;

    cout << "INITIAL INSERTIONS\n";
    for(int i = 0; i < n; i++)
    {
        tree.insert(values[i]);
        cout << "Inserted: " << values[i] << endl;
    }

    // Additional insertion
    cout << "\nINSERTING 6\n";
    tree.insert(6);

    // given deletions
    int deletions[] = {80, 75, 65, 55, 45, 35};

    cout << "\nDELETIONS\n";
    for(int i = 0; i < 6; i++)
    {
        tree.remove(deletions[i]);
        cout << "Deleted: " << deletions[i] << endl;
    }

    cout << "\nFINAL AVL TREE\n";
    tree.display(tree.root);

    cout << "\nAVL PROPERTY: ";

    if(tree.isAVL(tree.root))
        cout << "IT IS AVL\n";
    else
        cout << "NOT AVL\n";

    cout << "\nINORDER: ";
    tree.inorder(tree.root);

    cout << "\nPOSTORDER: ";
    tree.postorder(tree.root);

    cout << "\nPREORDER: ";
    tree.preorder(tree.root);

    cout << "\nLEVELORDER: ";
    tree.levelOrder(tree.root);

    cout << endl;

    return 0;
}