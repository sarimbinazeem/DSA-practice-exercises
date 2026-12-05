/*
Task 02: [20 Marks]
Bilal runs “Pakistan Laptop”. His notebook is now so messy that he once sold a gaming laptop
for the price of a charger. To save his reputation, he wants to develop an AVL Tree-based system
with the following requirements:
1. Data Storage
Each laptop must be stored as a record containing:
 model (string)
 highestSellingPrice (integer, PKR)
 lowestPurchasePrice (integer, PKR)
The AVL tree must be ordered by highestSellingPrice.
Laptops with the same selling price are allowed, as different models can have the same selling
price.
Ties must be broken alphabetically by model name so that every node has a unique position.
2. Insertion
Insertion must reject a record, with an appropriate message, if:
 It has the same model and selling price as an existing record.
 Its lowestPurchasePrice is greater than its highestSellingPrice, since Bilal refuses to
enter deals that lose money.

Every successful insertion must rebalance the tree. The program must print which rotation (LL,
RR, LR, or RL) was performed.

3. Deletion
Deletion must work by selling price. It must remove all laptops with that exact
highestSellingPrice, including nodes with two children. The tree must rebalance after each
removal. The program must print how many records were deleted, or &quot;not found&quot; if no matching
records existed.
4. Range Search
The range search must take a price range and return every laptop whose highestSellingPrice falls
within the specified range. Both range boundaries must be inclusive. Results must be sorted by
selling price. Results must be sorted by selling price. If a customer enters the bounds in the
wrong order (low &gt; high), the program must swap them instead of failing. The search must skip
subtrees that cannot contain a match rather than scanning all nodes.
5. Display
A display function must show the in-order listing containing:
 Model
 Selling Price
 Purchase Price
 Each node`s height
 Each node`s balance factor
It must also display:
 Total number of records
 Overall tree height
6. Implementation Constraints
Prices must be integers to avoid floating-point comparison errors.
7. Demonstration Requirements
 Demonstrate the program with at least 12 laptops.
 Include at least two laptops with the same selling price.
 Include inputs that trigger all four rotation cases (LL, RR, LR, and RL).
 Include one rejected insertion of each kind:
o Duplicate model and selling price.
o Purchase price greater than selling price.
 Perform one range search with reversed bounds.
 Perform one deletion of a selling price shared by multiple laptops.
 Display the tree before and after each deletion.
8. Dry Run
 Provide a dry run of insertion and deletion operations in the AVL tree.

 Show all rotations step by step as required.
 The dry run must cover all 12 laptops.
*/

#include <iostream>
using namespace std;

class Node{
    public:
        string model;
        int sellingPrice;
        int purchasePrice;
        int height;
        Node* left;
        Node* right;

        Node(string m, int s, int p)
        {
            model = m;
            sellingPrice = s;
            purchasePrice = p;
            height = 1;
            left = NULL;
            right = NULL;
        }
};

class AVL{
    public:
        Node*root;
        AVL(){
            root = NULL;
        }

        int height(Node* node)
        {
            if(node == NULL)
                return 0;

            return node->height;
        }

        int getBalanceFactor(Node* node)
        {
            if(node == NULL)
                return 0;

            return height(node->left) - height(node->right);
        } 
        
        Node* rightRotate(Node* y)
        {
            Node* x = y->left;
            Node* T2 = x->right;

            x->right = y;
            y->left = T2;

            y->height = 1 + max(height(y->left), height(y->right));
            x->height = 1 + max(height(x->left), height(x->right));

            return x;
        }

        Node* leftRotate(Node* x)
        {
            Node* y = x->right;
            Node* T2 = y->left;

            y->left = x;
            x->right = T2;

            x->height = 1 + max(height(x->left), height(x->right));
            y->height = 1 + max(height(y->left), height(y->right));

            return y;
        }

        bool isSmaller(int sell, string model, Node* node)
        {
            if(sell < node->sellingPrice)
                return true;

            if(sell > node->sellingPrice)
                return false;

            //if both selling prices are equal
            return model < node->model;
        }

        bool searchDuplicate(Node* root, string model, int sell)
        {
            if(root == NULL)
                return false;

            if(root->sellingPrice == sell && root->model == model)
                return true;

            if(isSmaller(sell, model, root))
                return searchDuplicate(root->left, model, sell);

            return searchDuplicate(root->right, model, sell);
        }

        Node* insertNode(Node* root, string model, int sell, int purchase){
            if(root == NULL){
                return new Node(model,sell,purchase);
            }

            if(isSmaller(sell, model, root)){
                root->left = insertNode(root->left, model, sell, purchase);
            }
            else{
                root->right = insertNode(root->right, model, sell, purchase);
            }

            root->height = 1 + max(height(root->left),height(root->right));
            int balance = getBalanceFactor(root);

             // LL case
            if(balance > 1 && isSmaller(sell, model, root->left)){
                cout << "LL Rotation performed\n";
                return rightRotate(root);
            }

            // LR case
            if(balance > 1 && !isSmaller(sell, model, root->left)){
                cout << "LR Rotation performed\n";
                root->left = leftRotate(root->left);
                return rightRotate(root);
            }

            // RR case
            if(balance < -1 && !isSmaller(sell, model, root->right)){
                cout << "RR Rotation performed\n";
                return leftRotate(root);
            }

            // RL case
            if(balance < -1 && isSmaller(sell, model, root->right)){
                cout << "RL Rotation performed\n";
                root->right = rightRotate(root->right);
                return leftRotate(root);
            }

            return root;
        }

        void insert(string model, int sell, int purchase)
        {
            if(purchase > sell){
                cout << "Insertion rejected: Purchase price is greater than selling price.\n";
                return;
            }

            if(searchDuplicate(root, model, sell)){
                cout << "Insertion rejected: Duplicate model and selling price.\n";
                return;
            }

            cout << "\nInserting: " << model << endl;
            root = insertNode(root, model, sell, purchase);
            cout << "Insertion successful.\n";
        }

        Node* findMin(Node* root)
        {
            Node* current = root;

            while(current->left != NULL){
                current = current->left;
            }

            return current;
        }

        Node*deleteNode (Node*root, int sell,string model){
            if(root== NULL){
                return root;
            }

            if(sell < root->sellingPrice || (sell == root->sellingPrice && model < root->model)){
                root->left = deleteNode(root->left, sell, model);
            }
            else if(sell > root->sellingPrice ||  (sell == root->sellingPrice && model > root->model)){
                root->right = deleteNode(root->right, sell, model);
            }            
            else{
                // No child or one child
                if(root->left == NULL || root->right == NULL){
                    Node* temp;

                    if(root->left != NULL)
                        temp = root->left;
                    else
                        temp = root->right;

                    delete root;
                    return temp;
                }
                //successor of root
                Node* temp = findMin(root->right);

                //swap the successor with root
                root->model = temp->model;
                root->sellingPrice = temp->sellingPrice;
                root->purchasePrice = temp->purchasePrice;

                //delete tht successor
                root->right = deleteNode(root->right,temp->sellingPrice, temp->model);
            }

            root->height = 1 + max(height(root->left), height(root->right));
            int balance = getBalanceFactor(root);

            //Rotation
            if(balance > 1 && getBalanceFactor(root->left) >= 0){
                cout<<"Deletion: LL rotation\n";
                return rightRotate(root);
            }
            else if(balance >1 && getBalanceFactor(root->left) <0){
                cout << "Deletion: LR Rotation \n";
                root->left = leftRotate(root->left);
                return rightRotate(root);               
            }
            else if(balance < -1 && getBalanceFactor(root->right) <= 0){
                cout << "Deletion: RR Rotation \n";
                return leftRotate(root);               
            }
            else if(balance < -1 && getBalanceFactor(root->right) > 0){
                cout << "Deletion: RL Rotation \n";
                root->right = rightRotate(root->right);
                return leftRotate(root);               
            }

            return root;
        }

        void inOrder(Node* root)
        {
            if(root == NULL)
                return;

            inOrder(root->left);

            cout << "Model: " << root->model<< " | Selling Price: " << root->sellingPrice<< " | Purchase Price: " << root->purchasePrice<< " | Height: " << root->height<< " | Balance Factor: " << getBalanceFactor(root)<< endl;

            inOrder(root->right);
        }

        int countNodes(Node* root)
        {
            if(root == NULL)
                return 0;

            return 1 + countNodes(root->left) + countNodes(root->right);
        }

        void display()
        {
            cout << "\n--------- AVL TREE ----------\n";

            inOrder(root);

            cout << "\nTotal Records: " << countNodes(root) << endl;
            cout << "Overall Tree Height: " << height(root) << endl;

        }

        //deletion by price
        // Find a model having the required selling price
        string findModelByPrice(Node* root, int sell)
        {
            if(root == NULL)
                return "";

            if(root->sellingPrice == sell)
                return root->model;

            if(sell < root->sellingPrice)
                return findModelByPrice(root->left, sell);

            return findModelByPrice(root->right, sell);
        }
        
        void deletePrice(int sell){
            int count = 0;

            while(true){
                string model = findModelByPrice(root,sell);
                if(model == "") break; // no model found

                cout << "\n before deletion: " << model << endl;
                display();

                root = deleteNode(root, sell, model);
                count++;

                cout << "\n after DELETION: " << model << endl;
                display();
            }

            if(count == 0){
                cout << "\nPrice not found.\n";
            }
            else{
                cout << "\nTotal records deleted: " << count << endl;
            }
        }

        void rangeSearch(Node*root, int low , int high){
            if(root== NULL){
                return ;
            }

            if(root->sellingPrice >= low){
                rangeSearch(root->left,low,high);
            }
            if(root->sellingPrice >= low && root->sellingPrice <=high){
                cout << "Model: " << root->model<< " | Selling Price: " << root->sellingPrice<< " | Purchase Price: " << root->purchasePrice << endl;            
            }
            if(root->sellingPrice <= high){
                rangeSearch(root->right,low,high);
            }
        }

        void searchRange(int low,int high){
            //if low and high are wrong we swap
            if(low>high){
                swap(low,high);
                cout << "Bounds were reversed. Swapped them.\n";
            }
            cout << "\nRANGE SEARCH (" << low << " to " << high << ")\n";

            rangeSearch(root, low, high);           
        }


};

int main(){
    //LL rotation
    cout<<"\n====== LL Case======\n";
    AVL LL;
    LL.insert("C",250,100);
    LL.insert("B",200,50);
    LL.insert("A",100,20); 
    LL.display();

    //  RR rotation
    cout << "\n====== RR ROTATION ===== \n";
    AVL RR;
    RR.insert("A", 100, 50);
    RR.insert("B", 200, 150);
    RR.insert("C", 300, 200);
    RR.display();

    //  LR rotation
    cout << "\n====== LR ROTATION ====== \n";
    AVL LR;
    LR.insert("C", 30, 20);
    LR.insert("A", 10, 5);
    LR.insert("B", 20, 15);
    LR.display();

    //  RL rotation
    cout << "\n====== RL ROTATION ====== \n";
    AVL RL;
    RL.insert("A", 100, 50);
    RL.insert("C", 300, 200);
    RL.insert("B", 200, 150);
    RL.display();  

    cout << "\n===== INVENTORY =====\n";
    AVL tree;

    //12 laptops
    tree.insert("HP Envy", 50000, 42000); //same selling privce as elitebook
    tree.insert("HP Pavilion", 30000, 25000);
    tree.insert("Dell Inspiron", 70000, 62000);
    tree.insert("Acer Aspire", 20000, 16000);
    tree.insert("Asus VivoBook", 40000, 35000);
    tree.insert("MSI Gaming", 60000, 52000); //same price as DELL
    tree.insert("Apple MacBook", 80000, 70000);
    tree.insert("HP EliteBook", 50000, 43000);
    tree.insert("Lenovo ThinkPad", 55000, 47000);
    tree.insert("Dell XPS", 60000, 58000);
    tree.insert("Acer Nitro", 75000, 68000);
    tree.insert("Asus TUF", 90000, 81000);

    // Rejected 
    tree.insert("HP EliteBook", 50000, 44000);
    tree.insert("HP Victus", 45000, 50000);

    // Display all laptops
    cout << "\nINITIAL INVENTORY\n";
    tree.display();

    // Reversed Range
    tree.searchRange(70000, 40000);

    // Delete all laptops having selling price 50000
    tree.deletePrice(50000);

    cout << "\n======FINAL INVENTORY======\n";
    tree.display();

    return 0;

}