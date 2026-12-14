
#include <iostream>
#include <string>
using namespace std;

void generateStrings(char chars[], int k, int n, string current) {

    // Base case
    if (current.length() == n) {
        cout << current << endl;
        return;
    }

    // Try every available character
    for (int i = 0; i < k; i++) {
        generateStrings(chars, k, n, current + chars[i]);
    }
}

int main() {
    char chars[] = {'A', 'B'};
    int k = 2;
    int n = 2;

    generateStrings(chars, k, n, "");

    return 0;
}
