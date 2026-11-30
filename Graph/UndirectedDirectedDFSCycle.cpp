/*
Task 2: Water Pipeline Inspector
Topic: DFS + Cycle Detection
A city water company has two kinds of pipe networks. The old network has two-way pipes between N
junctions. The new network has one-way pipes (water flows only in one direction). A loop in either
network wastes water and pressure, so the company wants a program to find every problem.
Your program should:
1. Read both networks from the user. Store the old one as an undirected graph and the new one
as a directed graph.
2. For the old network, use DFS with a parent[] array to find a loop and print the exact junctions
in the loop, e.g. 3 → 6 → 8 → 3.
3. For the new network, use DFS with three states (0 = not visited, 1 = in current path, 2 = finished)
to find a loop and print its junctions.
4. Suggest one pipe to remove from each loop. Remove it and run the check again. Keep doing this
until no loop is left, and print every pipe that was removed.
5. At the end, print &quot;Network is safe&quot; and the total number of pipes removed.
*/

#include <iostream>
using namespace std;

const int MAX = 20;

int n;

int oldGraph[MAX][MAX] = {0};
int newGraph[MAX][MAX] = {0};

// Undirected
int removeU = -1;
int removeV = -1;

// Directed
int removeFrom = -1;
int removeTo = -1;

// Print cycle using parent array
// u = current junction
// v = ancestor junction
void printCycle(int u, int v, int parent[])
{
    int path[MAX];
    int count = 0;

    int current = u;

    while (current != v)
    {
        path[count++] = current;
        current = parent[current];
    }

    cout << "Cycle: " << v;

    for (int i = count - 1; i >= 0; i--)
    {
        cout << " -> " << path[i];
    }

    cout << " -> " << v << endl;
}


// DFS for undirected graph
bool DFSUndirected(int u, int parent[], int visited[])
{
    visited[u] = 1;

    for (int v = 0; v < n; v++)
    {
        if (oldGraph[u][v] == 1)
        {
            if (visited[v] == 0)
            {
                parent[v] = u;

                if (DFSUndirected(v, parent, visited))
                {
                    return true;
                }
            }
            else if (v != parent[u])
            {
                cout << "\nUndirected cycle found:\n";

                printCycle(u, v, parent);

                removeU = u;
                removeV = v;

                return true;
            }
        }
    }

    return false;
}


// Find cycle in entire undirected graph
bool findUndirectedCycle()
{
    int visited[MAX] = {0};

    int parent[MAX];

    for (int i = 0; i < n; i++)
    {
        parent[i] = -1;
    }

    for (int i = 0; i < n; i++)
    {
        if (visited[i] == 0)
        {
            if (DFSUndirected(i, parent, visited))
            {
                return true;
            }
        }
    }

    return false;
}


// DFS for directed graph
bool DFSDirected(int u, int state[], int parent[])
{
    state[u] = 1; //visiteed

    for (int v = 0; v < n; v++)
    {
        if (newGraph[u][v] == 1)
        {
            if (state[v] == 0)
            {
                parent[v] = u;

                if (DFSDirected(v, state, parent))
                {
                    return true;
                }
            }
            else if (state[v] == 1)
            {
                cout << "\nDirected cycle found:\n";

                printCycle(u, v, parent);

                removeFrom = u;
                removeTo = v;

                return true;
            }
        }
    }

    state[u] = 2;

    return false;
}


// Find cycle in entire directed graph

bool findDirectedCycle()
{
    int state[MAX] = {0};

    int parent[MAX];

    for (int i = 0; i < n; i++)
    {
        parent[i] = -1;
    }

    for (int i = 0; i < n; i++)
    {
        if (state[i] == 0)
        {
            if (DFSDirected(i, state, parent))
            {
                return true;
            }
        }
    }

    return false;
}


// Remove cycles from old network
int removeUndirectedCycles()
{
    int removed = 0;

    cout << "\n========== OLD NETWORK ==========\n";

    while (findUndirectedCycle())
    {
        cout << "Removing pipe: "<< removeU << " - " << removeV << endl;

        oldGraph[removeU][removeV] = 0;
        oldGraph[removeV][removeU] = 0;

        removed++;
    }

    cout << "\nOld network is safe.\n";

    cout << "Pipes removed from old network: " << removed << endl;

    return removed;
}


// Remove cycles from new network

int removeDirectedCycles()
{
    int removed = 0;

    cout << "\n========== NEW NETWORK ==========\n";

    while (findDirectedCycle())
    {
        cout << "Removing pipe: " << removeFrom << " -> " << removeTo << endl;

        newGraph[removeFrom][removeTo] = 0;

        removed++;
    }

    cout << "\nNew network is safe.\n";

    cout << "Pipes removed from new network: " << removed << endl;

    return removed;
}


// Main function

int main()
{
    cout << "WATER PIPELINE INSPECTOR\n";

    cout << "\nEnter number of junctions: ";

    cin >> n;

    if (n < 1 || n > MAX)
    {
        cout << "Invalid number of junctions!\n";

        return 0;
    }


    // Read old undirected network

    int m;

    cout << "\nEnter number of pipes in old network: ";
    cin >> m;

    for (int i = 0; i < m; i++)
    {
        int a, b;

        cout << "Enter two junctions: ";
        cin >> a >> b;

        if (a < 0 || a >= n || b < 0 || b >= n)
        {
            cout << "Invalid junctions! Try again.\n";
            i--;
            continue;
        }

        if (oldGraph[a][b] == 1)
        {
            cout << "Pipe already exists! Try again.\n";
            i--;
            continue;
        }

        oldGraph[a][b] = 1;
        oldGraph[b][a] = 1;
    }

    cout << "\nEnter number of pipes in new network: ";
    cin >> m;

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cout << "Enter pipe direction (from to): ";
        cin >> a >> b;
        if (a < 0 || a >= n || b < 0 || b >= n)
        {
            cout << "Invalid junctions! Try again.\n";
            i--;
            continue;
        }

        if (newGraph[a][b] == 1)
        {
            cout << "Pipe already exists! Try again.\n";
            i--;
            continue;
        }

        newGraph[a][b] = 1;
    }


    // Remove cycles from both networks
    int oldRemoved = removeUndirectedCycles();
    int newRemoved = removeDirectedCycles();


    // Final report

    int totalRemoved = oldRemoved + newRemoved;

    cout << "\n========== FINAL REPORT ==========\n";

    cout << "Network is safe\n";

    cout << "Old network pipes removed: " << oldRemoved << endl;

    cout << "New network pipes removed: "<< newRemoved << endl;

    cout << "Total number of pipes removed: "<< totalRemoved << endl;

    return 0;
}
