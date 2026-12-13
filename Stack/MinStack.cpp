
#include <iostream>
using namespace std;

class MinStack
{
private:
    int arr[100];
    int minArr[100];
    int topIndex;

public:
    MinStack()
    {
        topIndex = -1;
    }

    void push(int value)
    {
        topIndex++;

        arr[topIndex] = value;

        if(topIndex == 0)
            minArr[topIndex] = value;
        else
        {
            //new topindex should have the most minimum (may it be previous min or new min)
            if(value < minArr[topIndex - 1])
                minArr[topIndex] = value;
            else
                minArr[topIndex] = minArr[topIndex - 1];
        }
    }

    void pop()
    {
        if(topIndex == -1)
        {
            cout << "Stack Empty\n";
            return;
        }

        topIndex--;
    }

    int top()
    {
        if(topIndex == -1)
            return -1;

        return arr[topIndex];
    }

    int getMin()
    {
        if(topIndex == -1)
            return -1;

        return minArr[topIndex];
    }
};

int main()
{
    MinStack s;

    s.push(5);
    s.push(3);
    s.push(7);
    s.push(2);

    cout << "Minimum: " << s.getMin() << endl;

    s.pop();

    cout << "Top: " << s.top() << endl;
    cout << "Minimum: " << s.getMin() << endl;

    return 0;
}
