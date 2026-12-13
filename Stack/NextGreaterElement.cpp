/*
Example: [4, 5, 2, 10]
Current	Action	Result
4	Push index 0	4 unresolved
5	5 greater than 4	NGE(4) = 5
2	Push index 2	2 unresolved
10	10 greater than 2 and 5	NGE(2) = 10, NGE(5) = 10
End	Remaining 10	NGE(10) = -1
*/
#include <iostream>
using namespace std;

void nextGreater(int arr[], int n)
{
    int result[100];
    int stack[100];
    int top = -1;

    for(int i = 0; i < n; i++)
    {
        //till next elements are greater than the stack indexes then rplace staCK INDEX
        //with the greater ones
        while(top != -1 && arr[i] > arr[stack[top]])
        {
            result[stack[top]] = arr[i];
            top--;
        }

        //push index into the stack
        stack[++top] = i;
    }

    //if there are elements that is the largest and the next element are nto
    //so fill the non-greater elements with -1
    while(top != -1)
    {
        result[stack[top]] = -1;
        top--;
    }

    for(int i = 0; i < n; i++)
    {
        cout << result[i] << " ";
    }
}

int main()
{
    int arr[] = {4, 5, 2, 10, 8};
    int n = 5;

    nextGreater(arr, n);

    return 0;
}
