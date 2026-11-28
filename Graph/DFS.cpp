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


void DFS(int u)
{
	//goes deep as possible
	visited[u] = true;
	cout << u << " ";
	
	for(int v = 0 ; v < V ; v++)
	{
		if(adj[u][v] == 1 && !visited[v]){
			//Backtracking -> goes to the deep as possible and backtrack to previouse node to see if 
			//another path exist
			DFS(v);
		}
	}
}

int main()
{
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(1, 4);
	
	DFS(0);
}