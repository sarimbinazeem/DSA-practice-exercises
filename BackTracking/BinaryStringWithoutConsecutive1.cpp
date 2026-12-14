/*
               ""
             /    \
            0      1
          /  \      |
         00   01    10
        / \    |   /  \
      000 001 010 100 101
*/
#include <iostream>
#include <string>
using namespace std;

void generateBinary(int n, string current) {

    // Base case
    if (current.length() == n) {
        cout << current << endl;
        return;
    }

    // Choice 1: Always allowed to add 0
    generateBinary(n, current + '0');

    // Choice 2: Add 1 only if previous character is not 1
    if (current.empty() || current[current.length() - 1] != '1') {
        generateBinary(n, current + '1');
    }
}

int main() {
    int n = 3;

    generateBinary(n, "");

    return 0;
}
