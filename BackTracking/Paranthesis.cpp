
#include <iostream>
#include <string>
using namespace std;

void generateParentheses(int n, string current,
                         int open, int close) {

    // Base case: used all N pairs
    if (open == n && close == n) {
        cout << current << endl;
        return;
    }

    // Choice 1: Add opening parenthesis
    if (open < n) {
        generateParentheses(n, current + '(',
                            open + 1, close);
    }

    // Choice 2: Add closing parenthesis
    if (close < open) {
        generateParentheses(n, current + ')',
                            open, close + 1);
    }
}

int main() {
    int n = 3;

    generateParentheses(n, "", 0, 0);

    return 0;
}
