/*
Problem: Implement a class RecentCounter that counts how many requests happened in the last 3000 milliseconds.

Every call to ping(t) adds a request at time t.

Count requests in the inclusive range:
\[
[t-3000,\ t]
\]

Example:
ping(1)     → 1
ping(100)   → 2
ping(3001)  → 3
ping(3002)  → 3
*/


#include <iostream>
using namespace std;

class RecentCounter
{
    int arr[10000];
    int front, rear;

public:
    RecentCounter()
    {
        front = 0;
        rear = -1;
    }

    int ping(int t)
    {
        arr[++rear] = t;

        //to see if new addition is in the range of [t-3000,t] if not then dequeue
        while(front <= rear && arr[front] < t - 3000)
        {
            front++;
        }

        //retur nsize
        return rear - front + 1;
    }
};

int main()
{
    RecentCounter r;

    cout << r.ping(1) << endl;
    cout << r.ping(100) << endl;
    cout << r.ping(3001) << endl;
    cout << r.ping(3002) << endl;

    return 0;
}
