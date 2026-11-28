#include <iostream>
using namespace std;

const int INF = 9999;
const int V = 6;

int graph[V][V];


void addEdge(int u ,int v , int w)
{
    graph[u][v] = w;
    graph[v][u] = w;
}

void primMST()
{
    int key[V]; //minimum edges
    int parent[V]; //MST
    bool inMST[V]; //visited array

    //initliaze
    for (int i = 0; i < V; i++) {
        key[i] = INF;
        inMST[i] = false;
    }   

    //start from 0
    key[0]= 0;
    parent[0] = -1;

    //find vertex with minmim key
    for(int count = 0 ; count < V-1 ; count++)
    {
        int u = -1;
        for(int v = 0 ; v <V ; v++)
        {
            //select the vertex that hasnt been selected and has the shortest weight
            if(!inMST[v] && (u==-1 || key[v] < key[u])){
                u = v;
            }
        }

        //mark as selected
        inMST[u] = true;

        //now we update the neughbors of the selected vertex with the minimum weighrt
        //basically we are updating the parent of that vertex with the minimum weighted 
        //vertex if it is the minimum and we do for each vertex.
        for(int v = 0 ; v < V ;v++)
        {
            //we check if it hasnt been selected and has a connected edge (enighbour)
            //and if the new edge's weight is shorter than previous or not
            if(!inMST[v] && graph[u][v] < key[v] && graph[u][v] != 0){
                parent[v] = u;
                key[v] = graph[u][v];
            }
        }
    }

    int weight = 0;
    cout<<"Edge\tWeight"<<endl;
    for(int i = 1 ; i < V ; i++)
    {
        cout<<parent[i]<<" - "<<graph[i][parent[i]]<<endl;
        weight+= graph[i][parent[i]];
    }

    cout<< "Total Weigh of MST: "<<weight<<endl;

}

int main() {
    // Example graph edges
    addEdge(0, 1, 4);
    addEdge(0, 2, 4);
    addEdge(1, 2, 2);
    addEdge(2, 3, 3);
    addEdge(2, 5, 2);
    addEdge(2, 4, 4);
    addEdge(3, 4, 3);
    addEdge(5, 4, 3);

    primMST();
    return 0;
}