
#include <iostream>
using namespace std;

const int MAX = 20;
const int INF = 999999;

int n;
char areaName[MAX][30];
int graph[MAX][MAX];

void dijkstra(int source, int dist[], int parent[])
{
    int visited[MAX] = {0};

    for (int i = 0; i < n; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
    }

    dist[source] = 0;

    for (int count = 0; count < n; count++)
    {
        int u = -1;
        int minimum = INF;

        // Find minimum distance
        for (int i = 0; i < n; i++)
        {
            if (visited[i] == 0 && dist[i] < minimum)
            {
                minimum = dist[i];
                u = i;
            }
        }

        if (u == -1)
            break;

        visited[u] = 1;

        // Relax neighboring vertices
        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] != -1 && visited[v] == 0)
            {
                int newDistance = dist[u] + graph[u][v];

                if (newDistance < dist[v])
                {
                    dist[v] = newDistance;
                    parent[v] = u;
                }
            }
        }
    }
}


void printPath(int destination, int parent[])
{
    int path[MAX];
    int count = 0;

    int current = destination;

    while (current != -1)
    {
        path[count++] = current;
        current = parent[current];
    }

    for (int i = count - 1; i >= 0; i--)
    {
        cout << areaName[path[i]];

        if (i > 0)
            cout << " -> ";
    }
}

// Print the rider-to-customer trip without repeating restaurant
void printFullTrip(int restaurant, int customer,int riderParent[], int customerParent[])
{
    // First part: Rider to restaurant
    printPath(restaurant, riderParent);

    // Second part: Continue from restaurant to customer
    int path[MAX];
    int count = 0;

    int current = customer;

    while (current != restaurant && current != -1)
    {
        path[count++] = current;
        current = customerParent[current];
    }

    for (int i = count - 1; i >= 0; i--)
    {
        cout << " -> " << areaName[path[i]];
    }
}

int main()
{
    //Read areas
    cout << "Enter number of areas: ";
    cin >> n;

    if (n <= 0 || n > MAX)
    {
        cout << "Invalid number of areas." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Enter area " << i << " name: ";
        cin >> areaName[i];
    }

    // Initialize weighted adjacency matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j)
                graph[i][j] = 0; //distance to itself is 0
            else
                graph[i][j] = -1;
        }
    }

    // Read roads
    int roads;

    cout << "Enter number of roads: ";
    cin >> roads;

    if (roads < 0 || roads > n * (n - 1) / 2)
    {
        cout << "Invalid number of roads." << endl;
        return 0;
    }

    for (int i = 0; i < roads; i++)
    {
        int a, b, time;

        cout << "Enter road (area1 area2 time): ";
        cin >> a >> b >> time;

        if (a < 0 || a >= n || b < 0 || b >= n ||
            a == b || time < 0)
        {
            cout << "Invalid road information." << endl;
            return 0;
        }

        graph[a][b] = time;
        graph[b][a] = time;
    }

    // Restaurant and customer
    int restaurant, customer;

    cout << "\nEnter restaurant area index: ";
    cin >> restaurant;

    cout << "Enter customer area index: ";
    cin >> customer;

    if (restaurant < 0 || restaurant >= n ||customer < 0 || customer >= n)
    {
        cout << "Invalid area index." << endl;
        return 0;
    }

    int customerDist[MAX];
    int customerParent[MAX];

    dijkstra(restaurant, customerDist, customerParent);

    if (customerDist[customer] == INF)
    {
        cout << "\nDelivery not possible to this area" << endl;
        return 0;
    }

    int originalTime = customerDist[customer];

    cout << "\nFastest route: ";
    printPath(customer, customerParent);

    cout << "\nFastest travel time: "<< originalTime << " minutes" << endl;

    // Requirement 3: Find fastest rider
    int rider[3];

    for (int i = 0; i < 3; i++)
    {
        cout << "\nEnter starting area of rider "<< i + 1 << ": ";
        cin >> rider[i];

        if (rider[i] < 0 || rider[i] >= n)
        {
            cout << "Invalid rider area." << endl;
            return 0;
        }
    }

    int bestRider = -1;
    int fastestTime = INF;

    int bestRiderParent[MAX];

    for (int i = 0; i < 3; i++)
    {
        int dist[MAX];
        int parent[MAX];

        dijkstra(rider[i], dist, parent);

        if (dist[restaurant] < fastestTime)
        {
            fastestTime = dist[restaurant];
            bestRider = i;

            for (int j = 0; j < n; j++)
            {
                bestRiderParent[j] = parent[j];
            }
        }
    }

    if (bestRider == -1)
    {
        cout << "\nNo rider can reach the restaurant." << endl;
    }
    else
    {
        cout << "\nFastest Rider: Rider "<< bestRider + 1 << endl;

        cout << "Rider starting area: "<< areaName[rider[bestRider]] << endl;

        cout << "Time to restaurant: "<< fastestTime << " minutes" << endl;

        cout << "Full trip: ";

        printFullTrip( restaurant, customer, bestRiderParent, customerParent);

        cout << "\nTotal trip time: "<< fastestTime + originalTime<< " minutes" << endl;
    }

    //  Rush hour modification
    int a, b, choice;

    cout << "\n========== RUSH HOUR ==========\n";

    cout << "Enter road endpoints to modify: ";
    cin >> a >> b;

    if (a < 0 || a >= n || b < 0 || b >= n || a == b || graph[a][b] == -1)
    {
        cout << "Invalid road or road does not exist." << endl;
        return 0;
    }

    cout << "1. Double road travel time\n";
    cout << "2. Block road\n";
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1)
    {
        graph[a][b] = graph[a][b] * 2;
        graph[b][a] = graph[b][a] * 2;
    }
    else if (choice == 2)
    {
        graph[a][b] = -1;
        graph[b][a] = -1;
    }
    else
    {
        cout << "Invalid choice." << endl;
        return 0;
    }

    // Run Dijkstra again after rush hour modification
    int newDist[MAX];
    int newParent[MAX];

    dijkstra(restaurant, newDist, newParent);

    cout << "\n========== UPDATED ROUTE ==========\n";

    // Check customer reachability
    if (newDist[customer] == INF)
    {
        cout << "Delivery not possible to this area" << endl;
    } 
    else
    {
        cout << "New fastest route: ";
        printPath(customer, newParent);

        cout << "\nNew travel time: "<< newDist[customer] << " minutes" << endl;
        cout << "Minutes added: "<< newDist[customer] - originalTime<< " minutes" << endl;
    }

    return 0;
}
