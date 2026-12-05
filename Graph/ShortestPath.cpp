
#include <iostream>
using namespace std;

const int V = 7;
const int E = 12;
const int INF = 999999;

class Edge{
    public:
        int u , v , weight;
};

//KRUSKAL HELPER
int findParent(int parent[],int x)
{
    if(parent[x] == x)
        return x;

    return findParent(parent, parent[x]);    
}   

bool unionSets(int parent[], int a, int b)
{
    int rootA = findParent(parent, a);
    int rootB = findParent(parent, b);

    if(rootA == rootB)
        return false;

    parent[rootB] = rootA;
    return true;
}

//distance printing
// Display distance table
void displayDistance(int dist[], int Predecessor[], bool visited[])
{
    cout << "\nVertex\tDistance\tPredecessor\tVisited\n";

    for(int i = 0; i < V; i++)
    {
        cout << i + 1 << "\t";

        if(dist[i] == INF)
            cout << "INF";
        else
            cout << dist[i];

        cout << "\t\t";

        if(Predecessor[i] == -1)
            cout << "-";
        else
            cout << Predecessor[i] + 1;

        cout << "\t\t";

        if(visited[i])
            cout << "Yes";
        else
            cout << "No";

        cout << endl;
    }
}

void dijkstra(int adj[V][V]){
    int dist[V];
    bool visited[V];
    int parent[V];

     for(int i = 0; i < V; i++)
    {
        dist[i] = INF;
        parent[i] = -1;
        visited[i] = false;
    }   
    dist[0] = 0;

    cout << "\n========== DIJKSTRA ALGORITHM ==========\n";

    for(int count = 0 ; count<V ; count++){
        int u = -1;
        int minimum = INF;
        
        //minimum distance
        for(int i = 0; i < V; i++)
        {
            if(!visited[i] && dist[i] < minimum)
            {
                minimum = dist[i];
                u = i;
            }
        }      
        
        if(u == -1)
            break;

        visited[u] = true;

        cout << "\nSelected Vertex: " << u + 1 << endl;

        //now relaxation
        for(int v = 0; v<V ;v++){
            if(adj[u][v] != 0 && !visited[v]){
                //if neighbour and not viisted
                int newDistance = dist[u] + adj[u][v];

                if(newDistance < dist[v]){
                    cout << "Update Vertex " << v + 1<< ": " << dist[v] << " -> "<< newDistance;

                    cout << ", Predecessor: "<< (parent[v] == -1 ? 0 : parent[v] + 1)<< " -> " << u + 1 << endl;

                    dist[v] = newDistance;
                    parent[v] = u;                   
                }
            }
        }

        cout << "\nDistance Table After Iteration " << count + 1 << endl;

        displayDistance(dist, parent, visited);


    }

    cout << "\nFinal Shortest Distances:\n";

    for(int i = 0; i < V; i++)
    {
        cout << "Vertex " << i + 1<< " = " << dist[i]<< ", Predecessor = ";

        if(parent[i] == -1)
            cout << "None";
        else
            cout << parent[i] + 1;

        cout << endl;
    }

    // Find path from Vertex 1 to Vertex 7
    int path[V];
    int count = 0;

    int current = 6;

    while(current != -1)
    {
        path[count] = current;
        count++;

        current = parent[current];
    }

    cout << "\nShortest Path from 1 to 7: ";

    for(int i = count - 1; i >= 0; i--)
    {
        cout << path[i] + 1;

        if(i != 0)
            cout << " -> ";
    }

    cout << "\nShortest Distance: " << dist[6] << endl;
}

void prim(int adj[V][V], int primMST[V][V])
{
    int key[V];
    int parent[V];
    bool inMST[V];

    for(int i = 0; i < V; i++)
    {
        key[i] = INF;
        parent[i] = -1;
        inMST[i] = false;
    }

    key[0] = 0;

    int totalCost = 0;

    cout << "\n========== PRIM'S ALGORITHM ==========\n";

    for(int count = 0; count < V; count++)
    {
        int u = -1;
        int minimum = INF;

        // Find minimum key vertex
        for(int i = 0; i < V; i++)
        {
            if(!inMST[i] && key[i] < minimum)
            {
                minimum = key[i];
                u = i;
            }
        }

        if(u == -1)
            break;

        inMST[u] = true;

        // First vertex has no parent
        if(parent[u] != -1)
        {
            cout << "Selected Edge: ("<< parent[u] + 1 << ", "<< u + 1 << ") Weight: "<< key[u] << endl;

            primMST[parent[u]][u] = 1;
            primMST[u][parent[u]] = 1;

            totalCost += key[u];
        }

        // Update adjacent vertices
        for(int v = 0; v < V; v++)
        {
            if(adj[u][v] != 0 && !inMST[v] && adj[u][v] < key[v])
            {
                key[v] = adj[u][v];
                parent[v] = u;
            }
        }
    }

    cout << "\nTotal Prim MST Cost: " << totalCost << " million\n";
}

// PART 3: KRUSKAL
void kruskal(Edge edges[], int kruskalMST[V][V])
{
    int parent[V];

    //parent to itself
    for(int i = 0; i < V; i++)
        parent[i] = i;

    // Sort edges using Bubble Sort
    for(int i = 0; i < E - 1; i++)
    {
        for(int j = 0; j < E - i - 1; j++)
        {
            if(edges[j].weight > edges[j + 1].weight)
            {
                Edge temp = edges[j];
                edges[j] = edges[j + 1];
                edges[j + 1] = temp;
            }
        }
    }

    int totalCost = 0;
    int selectedCount = 0;

    cout << "\n========== KRUSKAL'S ALGORITHM ==========\n";

    cout << "\nEdges in Ascending Order:\n";

    for(int i = 0; i < E; i++)
    {
        cout << "(" << edges[i].u + 1<< ", " << edges[i].v + 1<< ") Weight: " << edges[i].weight<< endl;
    }

    cout << "\nProcessing Edges:\n";

    for(int i = 0; i < E; i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        if(unionSets(parent, u, v))
        {
            cout << "Selected: ("<< u + 1 << ", " << v + 1<< ") Weight: " << w << endl;

            kruskalMST[u][v] = 1;
            kruskalMST[v][u] = 1;

            totalCost += w;
            selectedCount++;
        }
        else
        {
            cout << "Rejected (Cycle): ("<< u + 1 << ", " << v + 1<< ") Weight: " << w << endl;
        }
    }

    cout << "\nTotal Edges Selected: "<< selectedCount << endl;
    cout << "Total Kruskal MST Cost: "<< totalCost << " million\n";
}

// PART 4: Compare both MSTs
void compareMST(int primMST[V][V],int kruskalMST[V][V])
{
    bool same = true;

    for(int i = 0; i < V; i++)
    {
        for(int j = 0; j < V; j++)
        {
            if(primMST[i][j] != kruskalMST[i][j])
                same = false;
        }
    }

    cout << "\n==========  COMPARISON ANALYSIS ==========\n";

    if(same)
    {
        cout << "Both algorithms produced the same MST.\n";
    }
    else
    {
        cout << "The algorithms produced different MSTs.\n";
    }
}

int main()
{
    int adj[V][V] = {0};

    // Given graph edges
    Edge edges[E] =
    {
        {0, 1, 2},
        {0, 2, 4},
        {0, 3, 1},
        {1, 3, 3},
        {1, 4, 10},
        {2, 3, 2},
        {2, 5, 5},
        {3, 4, 7},
        {3, 5, 8},
        {3, 6, 4},
        {4, 6, 6},
        {5, 6, 1}
    };

    // Build undirected adjacency matrix
    for(int i = 0; i < E; i++)
    {
        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].weight;

        adj[u][v] = w;
        adj[v][u] = w;
    }

    int primMST[V][V] = {0};
    int kruskalMST[V][V] = {0};

    dijkstra(adj);
    prim(adj, primMST);
    kruskal(edges, kruskalMST);
    compareMST(primMST, kruskalMST);

    return 0;
}