/*
A disaster response center uses an N × M matrix to represent affected areas, where each cell
contains the number of people requiring rescue and -1 represents an inaccessible area; a second
N × M matrix stores the number of rescue units required for each corresponding area, with -1 for
inaccessible cells. The rescue team has a limited number of rescue units and cannot rescue every
area, so it must recursively decide whether to select or skip each accessible area. A selected area
can be rescued only once, its required units must be available, and the total units used must not
exceed the team’s capacity. At least one area from each row containing affected people must be
selected, and selecting two high-risk areas together requires one additional rescue unit. The
objective is to rescue the maximum possible number of people while satisfying all conditions. If
a decision makes it impossible to satisfy the remaining requirements, the program must
backtrack and try another decision. Finally, display the selected matrix positions, total people
rescued, total rescue units used, and remaining units; if no valid allocation exists, display an
appropriate message.
Sample Matrix
People Matrix:
8 12 -1 6
5 10 7 -1
-1 9 15 4
6 -1 8 11
Rescue Units Required:
2 3 -1 2
1 3 2 -1
-1 2 4 1
2 -1 2 3
*/
#include <iostream>
using namespace std;

const int N = 4;
const int M = 4;
const int CAPACITY = 12; //no more than 12 units
const int HIGH_RISK = 10; // no more than 10 people

int people[N][M] = {
    {8, 12, -1, 6},
    {5, 10, 7, -1},
    {-1, 9, 15, 4},
    {6, -1, 8, 11}
};

int units[N][M] = {
    {2, 3, -1, 2},
    {1, 3, 2, -1},
    {-1, 2, 4, 1},
    {2, -1, 2, 3}
};

bool selected[N][M] = {false};
bool bestSelected[N][M] = {false};
bool rowSelected[N] = {false}; //if each row has one selected area

int bestPeople = -1; //maximum peopel resuced so far
int bestUnits = 0;
bool found = false;

void allocateRescue(int pos, int usedUnits, int rescuedPeople, int highRiskCount) {

    // Capacity exceeded of rescue unit
    if (usedUnits > CAPACITY)
        return;

    for (int r = 0; r < N; r++) {
        //check if any row has atleast one accessible area
        bool hasArea = false;

        for (int c = 0; c < M; c++) {
            if (people[r][c] != -1)
                hasArea = true;
        }


        if (hasArea && !rowSelected[r]) {

            bool possible = false;
            
            //if it have an area and the row hasnt been selected
            for (int c = 0; c < M; c++) {
                if (r * M + c >= pos && people[r][c] != -1) {
                    possible = true;
                }
            }

            if (!possible)
                return;
        }
    }

    // All matrix positions processed
    if (pos == N * M) {

        // Check that every affected row is covered
        for (int r = 0; r < N; r++) {

            bool hasArea = false;

            for (int c = 0; c < M; c++) {
                if (people[r][c] != -1)
                    hasArea = true;
            }

            if (hasArea && !rowSelected[r])
                return;
        }

        // Update best allocation
        if (rescuedPeople > bestPeople || (rescuedPeople == bestPeople && usedUnits < bestUnits)) {

            bestPeople = rescuedPeople;
            bestUnits = usedUnits;
            found = true;

            for (int r = 0; r < N; r++) {
                for (int c = 0; c < M; c++) {
                    bestSelected[r][c] = selected[r][c];
                }
            }
        }

        return;
    }

    //2D matrix calcualtion of row and column
    int r = pos / M;
    int c = pos % M;

    // Inaccessible area: skip it
    if (people[r][c] == -1) {
        allocateRescue(pos + 1, usedUnits, rescuedPeople, highRiskCount);
        return;
    }

    // OPTION 1: SELECT the current area

    int extraUnit = 0;

    if (people[r][c] >= HIGH_RISK && highRiskCount > 0) {

        extraUnit = 1;
    }

    int totalCost = units[r][c] + extraUnit;

    if (usedUnits + totalCost <= CAPACITY) {

        bool previousRowStatus = rowSelected[r];

        selected[r][c] = true;
        rowSelected[r] = true;

        allocateRescue( pos + 1, usedUnits + totalCost,rescuedPeople + people[r][c],highRiskCount +(people[r][c] >= HIGH_RISK ? 1 : 0));

        // BACKTRACK
        selected[r][c] = false;
        rowSelected[r] = previousRowStatus;
    }

    // OPTION 2: SKIP the current area

    allocateRescue(pos + 1, usedUnits, rescuedPeople, highRiskCount);
}

int main() {

    allocateRescue(0, 0, 0, 0);

    if (!found) {
        cout << "No valid allocation exists.";
        return 0;
    }

    cout << "Selected Areas:\n";

    for (int r = 0; r < N; r++) {
        for (int c = 0; c < M; c++) {

            if (bestSelected[r][c]) {
                cout << "(" << r + 1 << ", "
                     << c + 1 << ")  ";

                cout << "People: " << people[r][c] << ", Units: " << units[r][c]
                     << endl;
            }
        }
    }

    cout << "\nTotal People Rescued: " << bestPeople << endl;

    cout << "Total Units Used: " << bestUnits << endl;

    cout << "Remaining Units: " << CAPACITY - bestUnits << endl;

    return 0;
}
