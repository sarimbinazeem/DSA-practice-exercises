
#include <iostream>
#include <string>
using namespace std;

bool isPalindrome(string str, int left, int right) {

    while (left < right) {

        if (str[left] != str[right])
            return false;

        left++;
        right--;
    }

    return true;
}

void printPartition(string current[], int size) {

    cout << "[ ";

    for (int i = 0; i < size; i++) {
        cout << current[i] << " ";
    }

    cout << "]" << endl;
}

void palindromePartition(string str, int start,
                         string current[], int size) {

    // Entire string has been partitioned
    if (start == str.length()) {
        printPartition(current, size);
        return;
    }

    // Try every possible ending index
    for (int end = start; end < str.length(); end++) {

        // Only choose palindromic substrings
        if (isPalindrome(str, start, end)) {

            string part = str.substr(start, end - start + 1);

            // Choose
            current[size] = part;

            // Explore remaining string
            palindromePartition(str, end + 1, current, size + 1);

            // Backtracking is automatic:
            // the next choice overwrites current[size].
        }
    }
}

int main() {

    string str = "aab";

    string current[100];

    palindromePartition(str, 0, current, 0);

    return 0;
}
