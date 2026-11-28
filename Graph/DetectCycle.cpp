#include <iostream>
using namespace std;

const int V =5;
int adj[V][V];

bool visited[V];

void addEdge(int u,int v)
{
	adj[u][v] = 1;
	adj[v][u] = 1;
}


bool detectCycle(int u, int parent)
{
	visited[u] = true;

	for(int v = 0 ; v < V ; v++)
	{
		// first we check if edge exist
		if(adj[u][v] == 1)
		{
			//check if it is alreadt visited
			if(!visited[v]){
				// now we do recursive call and detect the cycle for the next vertex and from where it came frome
				if(detectCycle(v,u)){
					return true;
				}
			}
			else if(v != parent){
				//if the visited vertex is not the vertex where it came from (parent)
				//there exists a cycle
				return true;
			}
		}
	}
	
	return false;// no cycle
}

int main() {
    addEdge(0, 1);
    addEdge(1, 2);
    addEdge(2, 3);
    addEdge(3, 1); // this edge makes the cycle 1-2-3

    if (detectCycle(0, -1))
        cout << "Graph contains a cycle" << endl;
    else
        cout << "Graph does not contain a cycle" << endl;

    return 0;
}