/*
Your university wants a navigation app for new students. The campus has N buildings (Library, Cafeteria,
CS Block, etc.) and walkways between them. All walkways are two-way. Some walkways get closed
during construction, so the app must keep working when the map changes.
Your program should:
1. Store the building names in an array and the walkways in an adjacency matrix. Also build an
adjacency list (linked list) from the same matrix.
2. Show a menu: add a walkway, close a walkway, show the map, find a route, and exit.
3. Find a route: take two buildings from the user and use BFS with a parent[] array to print the
route with the fewest walkways, e.g. Gate → Library → CS Block.
4. Print every building that is exactly 1, 2 and 3 walkways away from the main gate (use BFS
levels).
5. After a walkway is closed, use DFS to check if any building has become unreachable from the
main gate and print a warning with its name.
*/
#include <iostream>
using namespace std;

const int MAX = 20;

// Linked List Node
struct Node
{
    int vertex;
    Node* next;
};

char buildings[MAX][30];
int adj[MAX][MAX] = {0};
Node* adjList[MAX];

int n;

// Add node to adjacency list
void addNode(int i, int v)
{
    Node* temp = new Node;

    temp->vertex = v;
    temp->next = NULL;

    if (adjList[i] == NULL)
    {
        adjList[i] = temp;
    }
    else
    {
        Node* p = adjList[i];

        while (p->next != NULL)
            p = p->next;

        p->next = temp;
    }
}

// Delete old adjacency list and rebuild from matrix
void buildList()
{
    for (int i = 0; i < n; i++)
    {
        Node* p = adjList[i];

        while (p != NULL)
        {   
            Node* temp = p;
            p = p->next;
            delete temp;
        }

        adjList[i] = NULL;
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (adj[i][j] == 1)
                addNode(i, j);
        }
    }
}

// Display buildings
void showBuildings()
{
    cout << "\nBuildings:\n";

    for (int i = 0; i < n; i++)
    {
        cout << i << " - " << buildings[i];

        if (i == 0)
            cout << " (Main Gate)";

        cout << endl;
    }
}

// Add walkway
void addWalkway()
{
    int a, b;

    showBuildings();

    cout << "\nEnter two building indexes: ";
    cin >> a >> b;

    if (a < 0 || a >= n || b < 0 || b >= n || a == b)
    {
        cout << "Invalid buildings!\n";
        return;
    }

    if (adj[a][b] == 1)
    {
        cout << "Walkway already exists!\n";
        return;
    }

    adj[a][b] = 1;
    adj[b][a] = 1;

    buildList();

    cout << "Walkway added successfully!\n";
}

// Close walkway
void closeWalkway()
{
    int a, b;

    showBuildings();

    cout << "\nEnter two building indexes: ";
    cin >> a >> b;

    if (a < 0 || a >= n || b < 0 || b >= n || a == b)
    {
        cout << "Invalid buildings!\n";
        return;
    }

    if (adj[a][b] == 0)
    {
        cout << "Walkway does not exist!\n";
        return;
    }

    adj[a][b] = 0;
    adj[b][a] = 0;

    buildList();

    cout << "Walkway closed successfully!\n";

    // Check connectivity using DFS
    int visited[MAX] = {0};

    DFS(0, visited);

    bool disconnected = false;

    for (int i = 0; i < n; i++)
    {
        if (visited[i] == 0)
        {
            cout << "WARNING: " << buildings[i]
                 << " is unreachable from Main Gate!\n";

            disconnected = true;
        }
    }

    if (!disconnected)
        cout << "All buildings are still reachable.\n";
}

// Show adjacency matrix and adjacency list
void showMap()
{
    cout << "\nADJACENCY MATRIX:\n\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            cout << adj[i][j] << " ";
        }

        cout << endl;
    }

    cout << "\nADJACENCY LIST:\n\n";

    for (int i = 0; i < n; i++)
    {
        cout << buildings[i] << " -> ";

        Node* p = adjList[i];

        while (p != NULL)
        {
            cout << buildings[p->vertex] << " -> ";
            p = p->next;
        }

        cout << "NULL\n";
    }
}

// Breadth First Search
void BFS(int start, int destination)
{
    int visited[MAX] = {0};
    int parent[MAX];

    int q[MAX];
    int front = 0, rear = 0;

    for (int i = 0; i < n; i++)
        parent[i] = -1;

    visited[start] = 1;
    q[rear++] = start;

    while (front < rear)
    {
        int current = q[front++];

        if (current == destination)
            break;

        Node* p = adjList[current];

        while (p != NULL)
        {
            int v = p->vertex;

            if (visited[v] == 0)
            {
                visited[v] = 1;
                parent[v] = current;
                q[rear++] = v;
            }

            p = p->next;
        }
    }

    if (visited[destination] == 0)
    {
        cout << "No route available!\n";
        return;
    }

    // Reconstruct shortest path
    int path[MAX];
    int count = 0;

    int current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    cout << "\nShortest Route:\n";

    for (int i = count - 1; i >= 0; i--)
    {
        cout << buildings[path[i]];

        if (i > 0)
            cout << " -> ";
    }

    cout << "\nTotal walkways: " << count - 1 << endl;
}

// Print buildings exactly 1, 2 and 3 levels away
void showLevels()
{
    int visited[MAX] = {0};
    int distance[MAX];

    int q[MAX];
    int front = 0, rear = 0;

    for (int i = 0; i < n; i++)
        distance[i] = -1;

    visited[0] = 1;
    distance[0] = 0;

    q[rear++] = 0;

    while (front < rear)
    {
        int current = q[front++];

        Node* p = adjList[current];

        while (p != NULL)
        {
            int v = p->vertex;

            if (visited[v] == 0)
            {
                visited[v] = 1;
                distance[v] = distance[current] + 1;

                q[rear++] = v;
            }

            p = p->next;
        }
    }

    for (int level = 1; level <= 3; level++)
    {
        cout << "\nBuildings exactly " << level
             << " walkway(s) away:\n";

        bool found = false;

        for (int i = 0; i < n; i++)
        {
            if (distance[i] == level)
            {
                cout << buildings[i] << endl;
                found = true;
            }
        }

        if (!found)
            cout << "None\n";
    }
}

// Depth First Search
void DFS(int current, int visited[])
{
    visited[current] = 1;

    Node* p = adjList[current];

    while (p != NULL)
    {
        int v = p->vertex;

        if (visited[v] == 0)
        {
            DFS(v, visited);
        }

        p = p->next;
    }
}

int main()
{
    cout << "SMART CAMPUS NAVIGATION\n";

    cout << "Enter number of buildings (maximum 20): ";
    cin >> n;

    if (n < 1 || n > MAX)
    {
        cout << "Invalid number of buildings!\n";
        return 0;
    }

    for (int i = 0; i < n; i++)
        adjList[i] = NULL;

    cout << "\nEnter building names:\n";

    for (int i = 0; i < n; i++)
    {
        cout << "Building " << i << ": ";
        cin >> buildings[i];
    }

    cout << "\nBuilding 0 must be the Main Gate.\n";

    int edges;

    cout << "\nEnter number of initial walkways: ";
    cin >> edges;

    for (int i = 0; i < edges; i++)
    {
        int a, b;

        cout << "Enter walkway (two indexes): ";
        cin >> a >> b;

        if (a < 0 || a >= n || b < 0 || b >= n || a == b)
        {
            cout << "Invalid walkway! Try again.\n";
            i--;
            continue;
        }

        adj[a][b] = 1;
        adj[b][a] = 1;
    }

    buildList();

    int choice;

    do
    {
        cout << "\n========== MENU ==========\n";
        cout << "1. Add Walkway\n";
        cout << "2. Close Walkway\n";
        cout << "3. Show Map\n";
        cout << "4. Find Shortest Route\n";
        cout << "5. Show Buildings by Distance\n";
        cout << "6. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                addWalkway();
                break;

            case 2:
                closeWalkway();
                break;

            case 3:
                showMap();
                break;

            case 4:
            {
                int start, destination;

                showBuildings();

                cout << "\nEnter starting building index: ";
                cin >> start;

                cout << "Enter destination building index: ";
                cin >> destination;

                if (start < 0 || start >= n ||
                    destination < 0 || destination >= n)
                {
                    cout << "Invalid building index!\n";
                }
                else
                {
                    BFS(start, destination);
                }

                break;
            }

            case 5:
                showLevels();
                break;

            case 6:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 6);

    // Free adjacency list memory
    for (int i = 0; i < n; i++)
    {
        Node* p = adjList[i];

        while (p != NULL)
        {
            Node* temp = p;
            p = p->next;
            delete temp;
        }
    }

    return 0;
}
