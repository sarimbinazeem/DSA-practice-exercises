#include <iostream>
using namespace std;

const int V =5;
int adj[V][V];

int queue[V];
int front = 0 , rear = 0;

bool visited[V];

void addEdge(int u,int v)
{
	adj[u][v] = 1; //directed graph 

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

void topologicalSort()
{
	int indegrees[V] = {0};
	// count the in degrees
	for(int u = 0 ; u< V; u++){
		for(int v = 0 ; v < V ; v++)
		{
			if(adj[u][v] == 1)
			{
				indegrees[v]++;
			}
		}
	}
	
	//enqueue those with indegree 0
	for(int v = 0 ; v< V; v++){
		if(indegrees[v] == 0)
		{
			enqueue(v);
		}
	}
	
	//now we dequeue it and enqueue it's jneighbours (whose in degree is 0)
	int count = 0; //to keep track of vertices count
	
	while(!isEmpty())
	{
		int u = dequeue();
		cout<< u << " ";
		count++;
		
		for(int v = 0 ; v < V ; v++)
		{
			if(adj[u][v] == 1){
				//we decremenet 1 for the neighbors
				indegrees[v]--;
				
				//if indegree of the neighbor is 0 then enqueue it
				if(indegrees[v] == 0)
				{
					enqueue(v);
				}
			}
		}
	}
	
	cout<<endl;
	
	//check if printed number of vertices is equal to total number of vertices or not
	if(count!= V)
	{
		cout<<"Graph Contains A Cycle!\n";
	}
	
}

int main() {
    addEdge(0, 1);
    addEdge(0, 2);
    addEdge(1, 3);
    addEdge(3, 4);

    topologicalSort();

    return 0;
}