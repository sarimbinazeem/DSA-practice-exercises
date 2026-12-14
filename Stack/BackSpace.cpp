/*
The # character represents a backspace.

Examples:
s = "ab#c"  → "ac"
t = "ad#c"  → "ac"

Answer: true


s = "a#c"  → "c"
t = "b"    → "b"

Answer: false
*/
#include <iostream>
#include <string>
using namespace std;

bool backspaceCompare(string s, string t)
{
    int i = s.length() - 1;
    int j = t.length() - 1;

    while(i >= 0 || j >= 0)
    {
        int skip = 0;

        while(i >= 0)
        {
            if(s[i] == '#')
            {
                skip++;
                i--;
            }
            else if(skip > 0)
            {
                skip--;
                i--;
            }
            else
                break;
        }

        skip = 0;

        while(j >= 0)
        {
            if(t[j] == '#')
            {
                skip++;
                j--;
            }
            else if(skip > 0)
            {
                skip--;
                j--;
            }
            else
                break;
        }

        if(i >= 0 && j >= 0)
        {
            if(s[i] != t[j])
                return false;
        }
        else if(i >= 0 || j >= 0)
        {
            return false;
        }

        i--;
        j--;
    }

    return true;
}

int main()
{
    string s = "ab#c";
    string t = "ad#c";

    cout << backspaceCompare(s, t);

    return 0;
}
