/*
Task 3: Factory Production Line
Topic: Topological Sort
A car factory builds a car in N steps (frame, engine, wheels, paint, testing, etc.). Each step takes some
hours, and some steps can only start after other steps are finished. Steps that do not depend on each
other can be done at the same time by different teams.
Your program should:
1. Read the step names, the hours each step takes, and the dependency pairs (a b means step a
must finish before step b).
2. Use Kahn&#39;s algorithm to print a valid order of the steps. If the dependencies have a cycle, print
&quot;Invalid production plan&quot; and stop.
3. Find the earliest start time and earliest finish time of every step, and print them in a table.
4. Print the minimum number of hours needed to build one car.
5. Print the critical path: the chain of steps where any delay would delay the whole car. (Hint:
store which step decided the start time of each step, and walk back from the step that finishes
last.)
*/
#include <iostream>
using namespace std;

const int MAX = 20;

int main()
{
    int n;
    char stepName[MAX][30];
    int duration[MAX];

    int graph[MAX][MAX] = {0};
    int indegree[MAX] = {0};

    cout << "Enter number of steps: ";
    cin >> n;

    if (n <= 0 || n > MAX)
    {
        cout << "Invalid number of steps." << endl;
        return 0;
    }

    for (int i = 0; i < n; i++)
    {
        cout << "\nEnter name of step " << i << ": ";
        cin >> stepName[i];

        cout << "Enter hours required: ";
        cin >> duration[i];

        if (duration[i] < 0)
        {
            cout << "Invalid duration." << endl;
            return 0;
        }
    }

    // Read dependencies
    int m;

    cout << "\nEnter number of dependencies: ";
    cin >> m;

    if (m < 0 || m > n * n)
    {
        cout << "Invalid number of dependencies." << endl;
        return 0;
    }

    cout << "Enter dependencies (a b):\n";

    for (int i = 0; i < m; i++)
    {
        int a, b;
        cin >> a >> b;

        if (a < 0 || a >= n || b < 0 || b >= n)
        {
            cout << "Invalid step index." << endl;
            return 0;
        }

        if (graph[a][b] == 0)
        {
            graph[a][b] = 1;
            indegree[b]++;
        }
    }

    // Kahn's Algorithm
    int queue[MAX];
    int front = 0;
    int rear = -1;

    int topoOrder[MAX];
    int count = 0;

    //  Time arrays
    int earliestStart[MAX] = {0};
    int earliestFinish[MAX] = {0};
    int predecessor[MAX];

    for (int i = 0; i < n; i++)
    {
        predecessor[i] = -1;

        if (indegree[i] == 0)
        {
            queue[++rear] = i;
        }
    }

    // Process vertices using Kahn's Algorithm
    while (front <= rear)
    {
        int u = queue[front++];

        topoOrder[count++] = u;

        // Calculate earliest finish time
        earliestFinish[u] = earliestStart[u] + duration[u];

        for (int v = 0; v < n; v++)
        {
            if (graph[u][v] == 1)
            {
                // Update earliest start time
                if (earliestFinish[u] > earliestStart[v])
                {
                    earliestStart[v] = earliestFinish[u];
                    predecessor[v] = u;
                }

                indegree[v]--;

                if (indegree[v] == 0)
                {
                    queue[++rear] = v;
                }
            }
        }
    }

    // Check for cycle
    if (count != n)
    {
        cout << "\nInvalid production plan" << endl;
        return 0;
    }

    // Print topological order
    cout << "\nValid Production Order:\n";

    for (int i = 0; i < count; i++)
    {
        cout << stepName[topoOrder[i]];

        if (i < count - 1)
        {
            cout << " -> ";
        }
    }

    cout << endl;

    // Print earliest start and finish table
    cout << "\nStep\t\tStart\tFinish\n";

    for (int i = 0; i < n; i++)
    {
        cout << stepName[i] << "\t\t"
             << earliestStart[i] << "\t"
             << earliestFinish[i] << endl;
    }

    // Find minimum production time
    int totalHours = -1;
    int lastStep = -1;

    for (int i = 0; i < n; i++)
    {
        if (earliestFinish[i] > totalHours)
        {
            totalHours = earliestFinish[i];
            lastStep = i;
        }
    }

    cout << "\nMinimum hours required: "  << totalHours << endl;

    // Find critical path
    int path[MAX];
    int pathCount = 0;

    int current = lastStep;

    while (current != -1)
    {
        path[pathCount++] = current;
        current = predecessor[current];
    }

    cout << "\nCritical Path:\n";

    for (int i = pathCount - 1; i >= 0; i--)
    {
        cout << stepName[path[i]];

        if (i > 0)
        {
            cout << " -> ";
        }
    }

    cout << endl;

    return 0;
}
