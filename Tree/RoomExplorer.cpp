/*
Task 5: Treasure Cave
A cave has rooms joined by tunnels. From each room there are at most two tunnels, a left one
and a right one, and they only go deeper. Every room has some coins, but a room with a
negative number has a guard who takes coins from you. An explorer enters at room 1 and must
keep going deeper until a room with no tunnel. He cannot go back and cannot stop early.
Use the same cave shape as Task 4 with these coins: room 1: 5, room 2: −3, room 3: 4, room 4:
6, room 5: 2, room 6: −2, room 7: 9, room 8: 3, room 9: 1, room 10: −1.
1. Print how many different full routes exist.
2. Print the route with the most total coins and its total. If two routes give the same total,
choose the one that goes left first.
Output: 4 routes, Best route: 1 2 5 7 with 13 coins
*/

#include <iostream>
using namespace std;

const int MAX_ID = 10;

class Node
{
public:
    int room;
    int coins;
    Node* left;
    Node* right;
};

class BinaryTree
{
    public:
        Node* root;
        Node* rooms[MAX_ID + 1];

        BinaryTree()
        {
            root = NULL;

            for(int i = 0; i <= MAX_ID; i++)
            {
                rooms[i] = NULL;
            }
        }

        Node* createRoom(int id, int coins)
        {
            Node* newNode = new Node;

            newNode->room = id;
            newNode->coins = coins;
            newNode->left = NULL;
            newNode->right = NULL;

            rooms[id] = newNode;

            return newNode;
        }

        void build(int manager, int employee, char side)
        {
            if(side == 'L')
            {
                rooms[manager]->left = rooms[employee];
            }
            else if(side == 'R')
            {
                rooms[manager]->right = rooms[employee];
            }
        }

        void findBestRoute(Node*root, int sum, int path[],int depth, int &routeCount, int &bestSum,int bestPath[], int &bestLength){
            if(root==NULL){
                return;
            }
            path[depth] = root->room;
            sum+= root->coins;

            //base case : LEAF NODE
            if(root->left == NULL && root->right == NULL)
            { 
                routeCount++;

                // Update best route only if total is greater
                if(sum > bestSum)
                {
                    bestSum = sum;
                    bestLength = depth + 1;

                    for(int i = 0; i < bestLength; i++)
                    {
                        bestPath[i] = path[i];
                    }
                }

                return;                  
            }

            // Explore left route first
            findBestRoute(root->left, sum, path, depth + 1,routeCount, bestSum, bestPath, bestLength);

            // Explore right route
            findBestRoute(root->right, sum, path, depth + 1,routeCount, bestSum, bestPath, bestLength);        
        }
};

int main()
{
    BinaryTree tree;

    int coins[] = {0, 5, -3, 4, 6, 2, -2, 9, 3, 1, -1};

    // Create all rooms
    for(int i = 1; i <= MAX_ID; i++)
    {
        tree.createRoom(i, coins[i]);
    }

    tree.root = tree.rooms[1];

    // Build the cave using Task 4 structure
    tree.build(1, 2, 'L');
    tree.build(1, 3, 'R');

    tree.build(2, 4, 'L');
    tree.build(2, 5, 'R');

    tree.build(3, 6, 'R');

    tree.build(5, 7, 'L');

    tree.build(6, 8, 'L');
    tree.build(6, 9, 'R');

    tree.build(8, 10, 'L');

    int path[MAX_ID + 1];
    int bestPath[MAX_ID + 1];

    int routeCount = 0;
    int bestSum = INT_MIN;
    int bestLength = 0;

    tree.findBestRoute(tree.root, 0, path, 0,routeCount, bestSum, bestPath, bestLength);

    cout << routeCount << " routes" << endl;

    cout << "Best route: ";

    for(int i = 0; i < bestLength; i++)
    {
        cout << bestPath[i] << " ";
    }

    cout << "with " << bestSum << " coins" << endl;

}