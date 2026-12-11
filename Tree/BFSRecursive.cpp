#include <iostream>
using namespace std;

class BTNode { 
public:
    int item;      
    BTNode* left;  
    BTNode* right;

    BTNode(int val) : item(val), left(nullptr), right(nullptr) {}
};


int height(BTNode *node){
    if(node==NULL){
        return 0;
    }

    return 1 + max(height(node->left) , height(node->right));
}

void printLevel(BTNode *node, int level){
    if(node == NULL){
        return;
    }

    if(level == 1){
        cout<<node->item<<" ";
    }
    else if (level >1){
        printLevel(node->left, level-1);
        
        printLevel(node->right, level-1);
    }
}

void BFS(BTNode *node){
    int h = height(node);
    for(int level = 1 ; level <= h ;level++){
        printLevel(node, level);
    }
}