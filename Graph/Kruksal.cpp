#include <iostream>
using namespace std;

class Edge{
    public:
    int u,v,w;   
};

const int V =6;
const int E = 9;

int parent[V];

//find parent recursively with PATH COMPRESSION (changes the path to minimum weight)
int findParent(int x)
{
    if(parent[x] == x){
        return x;
    }

    return parent[x] = findParent(parent[x]);
}

//to make connected graph
void unionSet(int u , int v)
{   
    int a = findParent(u);
    int b = findParent(v);

    if(a!=b){
        parent[a]=  b;
    }

}

//sorting edges MINIMUM FIRST
void sortEdges(Edge edges[])
{
    for(int i = 0 ; i < E-1; i++)
    {
        for(int j = 0 ; j< E-1-i ; j++)
        {
            if(edges[j].w > edges[j+1].w)
            {   
                Edge temp = edges[j];
                edges[j] = edges[j+1];
                edges[j+1] = temp;
            }
        }
    }
}


void kruskalMST(Edge edges[])
{
    sortEdges(edges);

    //initially each vetex is a parent of its own
    for (int i = 0; i < V; i++) {
        parent[i] = i;
    }
    
    int total = 0;
    int count = 0 ; //to keep track of the vertices printed and ACTUAL vertices
    cout <<" MST EDGES: "<<endl;

    for(int i = 0 ; i < E && count < V-1 ; i++)
    {

        int u = edges[i].u;
        int v = edges[i].v;
        int w = edges[i].w;

        int a = findParent(u);
        int b = findParent(v);

        //if no cycle
        if(a!=b)
        {
            cout << u << " - " << v << " : " << w << endl;

            total += w;

            unionSet(a, b);

            count++;
        }
    }
    if (count == V - 1)
        cout << "Total MST Weight = " << total << endl;
    else
        cout << "MST does not exist. Graph is disconnected." << endl;
}

int main() {

    Edge edges[E] = {
        {0, 1, 4},
        {0, 2, 2},
        {1, 2, 1},
        {1, 3, 5},
        {2, 3, 8},
        {2, 4, 10},
        {3, 4, 2},
        {3, 5, 6},
        {4, 5, 3}
    };

    kruskalMST(edges);

    return 0;
}