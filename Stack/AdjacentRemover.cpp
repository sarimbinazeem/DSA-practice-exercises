/*
Input:  "abbaca"

Step 1: "abbaca" → "aaca"
Step 2: "aaca"   → "ca"

Output: "ca"
*/
#include <iostream>
#include <string>
using namespace std;

string removeDuplicates(string s)
{
    char stack[10000];
    int top = -1;

    for(int i = 0; i < s.length(); i++)
    {
        if(top != -1 && stack[top] == s[i])
        {
            top--;
        }
        else
        {
            stack[++top] = s[i];
        }
    }

    string result = "";

    for(int i = 0; i <= top; i++)
    {
        result += stack[i];
    }

    return result;
}

int main()
{
    string s = "abbaca";

    cout << removeDuplicates(s);

    return 0;
}
