/*
Task 5: Fibre Internet for Villages
Topic: Minimum Spanning Tree (Prim + Kruskal)
An internet company wants to connect N villages with fibre cable. Laying cable between two villages has
a cost (in lakh rupees). Some villages are already connected by an old cable, so those links cost nothing.
The company also has a fixed budget.
Your program should:
1. Read all possible cable links with their costs, the list of old links, and the budget.
2. Use Kruskal&#39;s algorithm (with a parent[] array to avoid cycles). Join the old links first, then
add new links from cheapest to most expensive. Print each new link and the total extra cost.

Lab Manual 11
3. Solve the same problem with Prim&#39;s algorithm (give old links a cost of 0) and check that both
totals are the same.
4. If the total cost is more than the budget, find and print the most villages that can still be
connected starting from village 0 without crossing the budget.
5. If some villages can never be connected (no cable link possible), print their names.
*/


#include <iostream>
using namespace std;

const int MAX = 20;
const int INF = 999999;

class Edge
{
public:
    int u, v, w;
};

int n;
int parent[MAX];

char village[MAX][30];

int graph[MAX][MAX];
int oldGraph[MAX][MAX];


// Recursive find with path compression
int findParent(int x)
{
    if (parent[x] == x)
    {
        return x;
    }

    return parent[x] = findParent(parent[x]);
}

// Union two sets
void unionSet(int u, int v)
{
    int a = findParent(u);
    int b = findParent(v);

    if (a != b)
    {
        parent[a] = b;
    }
}

// Sort edges from minimum to maximum
void sortEdges(Edge edges[], int E)
{
    for (int i = 0; i < E - 1; i++)
    {
        for (int j = 0; j < E - 1 - i; j++)
        {
            if (edges[j].w > edges[j + 1].w)
            {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }
}

// Kruskal MST
int kruskalMST(Edge edges[], int E, int oldLink[][2], int oldCount)
{
    // Initially every village is its own parent
    for (int i = 0; i < n; i++)
    {
        parent[i] = i;
    }

    int total = 0;
    int count = 0;

    cout << "\n========== KRUSKAL'S ALGORITHM ==========\n";

    // Join old links first (cost = 0)
    cout << "\nOld links (free):\n";

    for (int i = 0; i < oldCount; i++)
    {
        int u = oldLink[i][0];
        int v = oldLink[i][1];

        if (findParent(u) != findParent(v))
        {
            unionSet(u, v);
            count++;

            cout << village[u] << " - "
                 << village[v] << " : 0 lakh\n";
        }
    }

    // Sort new edges
    sortEdges(edges, E);

    cout << "\nNew links selected:\n";

    // Select cheapest edges without creating cycles
    for (int i = 0; i < E && count < n - 1; i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        if (findParent(u) != findParent(v))
        {
            cout << village[u] << " - "
                 << village[v] << " : "
                 << w << " lakh\n";

            total += w;

            unionSet(u, v);

            count++;
        }
    }

    if (count == n - 1)
    {
        cout << "\nTotal MST Weight = " << total << " lakh\n";
    }
    else
    {
        cout << "\nMST does not exist. Graph is disconnected.\n";
        cout << "Minimum spanning forest cost = " << total << " lakh\n";
    }

    return total;
}

int primMST()
{
    int key[MAX];
    int primParent[MAX];
    bool inMST[MAX];

    // Initialize
    for (int i = 0; i < n; i++)
    {
        key[i] = INF;
        primParent[i] = -1;
        inMST[i] = false;
    }

    int weight = 0;
    int components = 0;

    cout << "\n========== PRIM'S ALGORITHM ==========\n";
    cout << "Edge\t\tWeight\n";

    // Handle disconnected components too
    for (int start = 0; start < n; start++)
    {
        if (inMST[start])
        {
            continue;
        }

        key[start] = 0;

        while (true)
        {
            int u = -1;

            // Find vertex with minimum key
            for (int v = 0; v < n; v++)
            {
                if (!inMST[v] &&
                    (u == -1 || key[v] < key[u]))
                {
                    u = v;
                }
            }

            // No more reachable vertices in this component
            if (u == -1 || key[u] == INF)
            {
                break;
            }

            // Mark selected
            inMST[u] = true;

            // Print selected MST edge
            if (primParent[u] != -1)
            {
                cout << village[primParent[u]]
                     << " - " << village[u]
                     << "\t" << key[u] << endl;

                weight += key[u];
            }
            else
            {
                components++;
            }

            // Update neighbors
            for (int v = 0; v < n; v++)
            {
                if (!inMST[v] &&
                    graph[u][v] != -1 &&
                    graph[u][v] < key[v])
                {
                    primParent[v] = u;
                    key[v] = graph[u][v];
                }
            }
        }
    }

    if (components == 1)
    {
        cout << "Total Weight of MST: "
             << weight << " lakh\n";
    }
    else
    {
        cout << "Graph is disconnected.\n";
        cout << "Minimum spanning forest cost: "
             << weight << " lakh\n";
    }

    return weight;
}

void budgetPrim(int budget)
{
    int key[MAX];
    int primParent[MAX];
    bool inMST[MAX];

    for (int i = 0; i < n; i++)
    {
        key[i] = INF;
        primParent[i] = -1;
        inMST[i] = false;
    }

    key[0] = 0;

    int remaining = budget;
    int spent = 0;
    int count = 0;

    cout << "\n========== BUDGET-BASED CONNECTION ==========\n";

    for (int i = 0; i < n; i++)
    {
        int u = -1;

        // Find minimum key vertex
        for (int v = 0; v < n; v++)
        {
            if (!inMST[v] &&
                (u == -1 || key[v] < key[u]))
            {
                u = v;
            }
        }

        if (u == -1 || key[u] == INF)
        {
            break;
        }

        // Check budget
        if (key[u] > remaining)
        {
            break;
        }

        inMST[u] = true;
        count++;

        remaining -= key[u];
        spent += key[u];

        if (primParent[u] != -1)
        {
            cout << village[primParent[u]]
                 << " - " << village[u]
                 << " : " << key[u] << " lakh\n";
        }

        // Update neighboring villages
        for (int v = 0; v < n; v++)
        {
            if (!inMST[v] &&
                graph[u][v] != -1 &&
                graph[u][v] < key[v])
            {
                key[v] = graph[u][v];
                primParent[v] = u;
            }
        }
    }

    cout << "\nVillages connected:\n";

    for (int i = 0; i < n; i++)
    {
        if (inMST[i])
        {
            cout << village[i] << endl;
        }
    }

    cout << "\nTotal villages connected: " << count << endl;
    cout << "Money spent: " << spent << " lakh\n";
    cout << "Remaining budget: " << remaining << " lakh\n";
}


void DFS(int u, bool visited[])
{
    visited[u] = true;

    for (int v = 0; v < n; v++)
    {
        if (graph[u][v] != -1 && !visited[v])
        {
            DFS(v, visited);
        }
    }
}



int main()
{
    // Requirement 1: Read villages
    cout << "Enter number of villages: ";
    cin >> n;

    if (n <= 0 || n > MAX)
    {
        cout << "Invalid number of villages.\n";
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "Enter village " << i << " name: ";
        cin >> village[i];
    }

    // Initialize adjacency matrix
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            if (i == j)
                graph[i][j] = 0;
            else
                graph[i][j] = -1;

            oldGraph[i][j] = 0;
        }
    }

    // Read possible links
    int m;

    cout << "\nEnter number of possible cable links: ";
    cin >> m;

    if (m < 0 || m > n * (n - 1) / 2)
    {
        cout << "Invalid number of links.\n";
        return 0;
    }

    for (int i = 0; i < m; i++)
    {
        int a, b, cost;

        cout << "Enter link (a b cost): ";
        cin >> a >> b >> cost;

        if (a < 0 || a >= n || b < 0 || b >= n ||
            a == b || cost < 0 || graph[a][b] != -1)
        {
            cout << "Invalid link.\n";
            return 0;
        }

        graph[a][b] = cost;
        graph[b][a] = cost;
    }

    // Read old links
    int oldCount;
    int oldLink[MAX * MAX][2];

    cout << "\nEnter number of old links: ";
    cin >> oldCount;

    if (oldCount < 0 || oldCount > m)
    {
        cout << "Invalid number of old links.\n";
        return 0;
    }

    for (int i = 0; i < oldCount; i++)
    {
        int a, b;

        cout << "Enter old link (a b): ";
        cin >> a >> b;

        if (a < 0 || a >= n || b < 0 || b >= n ||
            a == b || graph[a][b] == -1 ||
            oldGraph[a][b] == 1)
        {
            cout << "Invalid old link.\n";
            return 0;
        }

        oldLink[i][0] = a;
        oldLink[i][1] = b;

        oldGraph[a][b] = 1;
        oldGraph[b][a] = 1;

        // Old links have zero cost
        graph[a][b] = 0;
        graph[b][a] = 0;
    }

    // Read budget
    int budget;

    cout << "\nEnter budget (in lakh): ";
    cin >> budget;

    if (budget < 0)
    {
        cout << "Invalid budget.\n";
        return 0;
    }

    // Create edge array for Kruskal
    Edge edges[MAX * MAX];
    int E = 0;

    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            // Old links are joined separately first
            if (graph[i][j] != -1 && oldGraph[i][j] == 0)
            {
                edges[E].u = i;
                edges[E].v = j;
                edges[E].w = graph[i][j];

                E++;
            }
        }
    }

    // Requirement 2: Kruskal
    int kruskalTotal = kruskalMST(edges, E, oldLink, oldCount);

    // Requirement 3: Prim
    int primTotal = primMST();

    // Compare results
    cout << "\n========== COMPARISON ==========\n";

    cout << "Kruskal Total: " << kruskalTotal << " lakh\n";
    cout << "Prim Total: " << primTotal << " lakh\n";

    if (kruskalTotal == primTotal)
    {
        cout << "Both algorithms produced the same total cost.\n";
    }
    else
    {
        cout << "Totals do not match.\n";
    }

    // Requirement 4: Budget
    if (kruskalTotal > budget)
    {
        cout << "\nMST cost exceeds budget.\n";
        budgetPrim(budget);
    }
    else
    {
        cout << "\nBudget is sufficient.\n";
    }

    // Requirement 5: Unconnectable villages
    bool visited[MAX] = {false};

    DFS(0, visited);

    cout << "\n========== UNCONNECTABLE VILLAGES ==========\n";

    bool found = false;

    for (int i = 0; i < n; i++)
    {
        if (!visited[i])
        {
            cout << village[i] << endl;
            found = true;
        }
    }

    if (!found)
    {
        cout << "All villages are reachable from village 0.\n";
    }

    return 0;
}
