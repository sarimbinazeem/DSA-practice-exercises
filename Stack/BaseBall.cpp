/*
Problem: You are given a list of operations representing baseball scores.

Operations:
Operation	Meaning
Integer x	Add score x
C	Remove the previous score
D	Add double the previous score
+	Add the sum of the previous two scores
*/


#include <iostream>
#include <string>
using namespace std;

int calPoints(string operations[], int n)
{
    int stack[1000];
    int top = -1;

    for(int i = 0; i < n; i++)
    {
        if(operations[i] == "C")
        {
            top--;
        }
        else if(operations[i] == "D")
        {
            stack[++top] = 2 * stack[top - 1];
        }
        else if(operations[i] == "+")
        {
            stack[++top] = stack[top - 1] + stack[top - 2];
        }
        else
        {
            stack[++top] = stoi(operations[i]);
        }
    }

    int sum = 0;

    for(int i = 0; i <= top; i++)
        sum += stack[i];

    return sum;
}

int main()
{
    string operations[] = {"5", "2", "C", "D", "+"};

    cout << calPoints(operations, 5);

    return 0;
}
