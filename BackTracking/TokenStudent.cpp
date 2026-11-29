/*
Question: 3
Design a Mess Token Management System that recursively distributes limited Breakfast, Lunch,
and Dinner tokens among students based on their minimum/maximum limits, meal category, and
priority. Each student must receive tokens within their allowed range, while students in the same
category cannot receive equal tokens. Higher-priority students must receive at least as many
tokens as lower-priority students, and the total allocation to high-priority students must exceed
low-priority allocation by a given threshold. At least one student must receive their minimum
allocation and at least one must receive their maximum allocation. Additional conditional rules,
such as category-specific limits and student-to-student restrictions, must also be satisfied. Use
recursion and backtracking to find a valid allocation; if necessary, use the minimum number of
emergency reserve tokens. Display the final allocation, category totals, emergency tokens used,
and unused tokens.
*/


#include <iostream>
#include <string>
using namespace std;

const int N = 5;

const int BREAKFAST = 0;
const int LUNCH = 1;
const int DINNER = 2;

const int LOW = 1;
const int HIGH = 2;

struct Student {
    string name;
    int category;
    int priority;
    int minimum;
    int maximum;
};

Student students[N] = {
    {"S1", BREAKFAST, HIGH, 2, 5},
    {"S2", BREAKFAST, LOW, 1, 4},
    {"S3", LUNCH, HIGH, 2, 6},
    {"S4", DINNER, LOW, 1, 3},
    {"S5", DINNER, HIGH, 2, 5}
};

int baseTokens = 12;
int threshold = 2;

int categoryMin[3] = {0, 0, 0};
int categoryMax[3] = {100, 100, 100};

bool cannotEqual[N][N] = {false};
bool mustAtLeast[N][N] = {false};

int allocation[N] = {0};
int bestAllocation[N] = {0};
int categoryTotal[3] = {0};

int totalUsed = 0;
int emergencyUsed = 0;
bool found = false;


// Check restrictions against previously allocated students
bool checkStudentRules(int pos, int tokens) {

    for (int i = 0; i < pos; i++) {

        // Same category cannot receive equal tokens
        if (students[i].category == students[pos].category && allocation[i] == tokens) {
            return false;
        }

        // Additional restriction: cannot receive equal tokens
        if (cannotEqual[pos][i] && tokens == allocation[i])
            return false;

        // Current student must receive at least as many as previous student
        if (mustAtLeast[pos][i] && tokens < allocation[i])
            return false;

        // Previous student must receive at least as many as current student
        if (mustAtLeast[i][pos] && allocation[i] < tokens)
            return false;

        // High priority must receive at least as many as low priority
        if (students[pos].priority == HIGH &students[i].priority == LOW && tokens < allocation[i])
            return false;

        if (students[pos].priority == LOW && students[i].priority == HIGH &&allocation[i] < tokens)
            return false;
    }

    return true;
}


void distributeTokens(int pos,int used, int highTotal,int lowTotal,bool gotMinimum,bool gotMaximum,int available) {

    // Stop if solution already found
    if (found)
        return;

    // Capacity exceeded
    if (used > available)
        return;

    // Base case: all students allocated
    if (pos == N) {

        // Check category-specific minimum and maximum
        for (int c = 0; c < 3; c++) {

            if (categoryTotal[c] < categoryMin[c] || categoryTotal[c] > categoryMax[c]) {
                return;
            }
        }

        // Check priority total difference
        if (highTotal < lowTotal + threshold)
            return;

        // At least one student must receive minimum and maximum
        if (!gotMinimum || !gotMaximum)
            return;

        // Valid allocation found
        found = true;

        for (int i = 0; i < N; i++)
            bestAllocation[i] = allocation[i];

        totalUsed = used;

        return;
    }

    // Try every possible token amount
    for (int tokens = students[pos].minimum;
         tokens <= students[pos].maximum;
         tokens++) {

        // Check student restrictions
        if (!checkStudentRules(pos, tokens))
            continue;

        int c = students[pos].category;

        // Check category maximum
        if (categoryTotal[c] + tokens > categoryMax[c])
            continue;

        // Calculate priority totals
        int newHigh = highTotal;
        int newLow = lowTotal;

        if (students[pos].priority == HIGH)
            newHigh += tokens;
        else
            newLow += tokens;

        // Check available tokens
        if (used + tokens > available)
            continue;

        // SELECT current allocation
        allocation[pos] = tokens;
        categoryTotal[c] += tokens;

        distributeTokens(
            pos + 1,
            used + tokens,
            newHigh,
            newLow,
            gotMinimum || tokens == students[pos].minimum,
            gotMaximum || tokens == students[pos].maximum,
            available
        );

        // BACKTRACK
        categoryTotal[c] -= tokens;
        allocation[pos] = 0;

        if (found)
            return;
    }
}


int main() {

    // Example additional restriction:
    // S1 and S3 cannot receive equal tokens
    cannotEqual[0][2] = true;
    cannotEqual[2][0] = true;

    // Example additional restriction:
    // S1 must receive at least as many tokens as S3
    mustAtLeast[0][2] = true;
    mustAtLeast[2][0] = false;

    int maximumReserve = 0;

    for (int i = 0; i < N; i++)
        maximumReserve += students[i].maximum;

    // Find minimum emergency reserve
    for (int reserve = 0; reserve <= maximumReserve; reserve++) {

        found = false;

        for (int c = 0; c < 3; c++)
            categoryTotal[c] = 0;

        int available = baseTokens + reserve;

        distributeTokens(
            0, 0, 0, 0, false, false, available
        );

        if (found) {
            emergencyUsed = reserve;
            break;
        }
    }

    // Display result
    if (!found) {
        cout << "No valid allocation exists.";
        return 0;
    }

    cout << "\nFINAL TOKEN ALLOCATION\n";

    for (int i = 0; i < N; i++) {
        cout << students[i].name
             << " = " << bestAllocation[i]
             << " tokens\n";
    }

    // Calculate category totals
    int totals[3] = {0, 0, 0};

    for (int i = 0; i < N; i++)
        totals[students[i].category] += bestAllocation[i];

    cout << "\nCATEGORY TOTALS\n";

    cout << "Breakfast: " << totals[BREAKFAST] << endl;
    cout << "Lunch: " << totals[LUNCH] << endl;
    cout << "Dinner: " << totals[DINNER] << endl;

    cout << "\nTotal Tokens Used: " << totalUsed << endl;

    cout << "Emergency Tokens Used: "
         << emergencyUsed << endl;

    cout << "Unused Tokens: "
         << baseTokens + emergencyUsed - totalUsed << endl;

    return 0;
}
