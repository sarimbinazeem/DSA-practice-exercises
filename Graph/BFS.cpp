#include <iostream>
using namespace std;

const int V =5;
int adj[V][V];

int queue[V];
int front = 0 , rear = 0;

bool visited[V];

void addEdge(int u,int v)
{
	adj[u][v] = 1;
	adj[v][u] = 1;
}

void enqueue(int val)
{
	queue[rear++] = val;
}

int dequeue()
{
	return queue[front++];
}

bool isEmpty()
{
	return front==rear;
}

void BFS(int startIndex)
{
	visited[startIndex] = true;
	enqueue(startIndex);
	
	while(!isEmpty()){
		int u = dequeue();
		cout<< u << " ";
		
		// now put adjacent elements
		for(int v = 0 ; v <V ; v++)
		{
			if(adj[u][v] == 1 && !visited[v]){
				enqueue(v);
				visited[v] = true;
			}
		}
	}
}

int main()
{
	addEdge(1,0);
	addEdge(0,4);
	addEdge(4,3);
	addEdge(3,2);
	
	BFS(0);
}