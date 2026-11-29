/*
A relay coach has N runners, each having a stamina value and a speed value. The runners must
be placed in a running order. During a race, a runner can successfully hand over to the next
runner only when the speed advantage of the current runner is sufficient to cover the stamina gap
between the two runners. If the next runner requires more stamina than the current runner can
compensate for through their speed, that pair cannot run consecutively. Using this information,
derive the numerical condition that determines whether two consecutive runners can be placed
together. Construct the running order using recursion and backtracking. At every step, select an
unused runner and check whether placing them after the previous runner is feasible. Also, neither
of the final two positions may contain a runner whose stamina is below the average stamina of
the team. The coach also wants to avoid duplicate-style arrangements. Therefore, after placing
two consecutive runners, determine whether swapping their positions would still satisfy the same
race conditions. If the swapped arrangement would also be valid, the current arrangement must
not be accepted. This check should be incorporated into the backtracking process, rather than
generating all permutations first. Print all running orders that satisfy all the conditions
*/

#include <iostream>
using namespace std;

class Runner{
    public:
        int stamina;
        int speed;
};

bool canFollow(Runner A, Runner B){
    //if back runner has greater speed as staima gap 
    return A.speed >= B.stamina - A.stamina;
}

// Display the completed order
void displayOrder(Runner runners[], int order[], int N)
{
    int i = 0;

    while(i < N)
    {
        cout << "Runner " << order[i] + 1<< " (Stamina: " << runners[order[i]].stamina
             << ", Speed: " << runners[order[i]].speed << ")" << endl;
        i++;
    }
}

void generateArrangement(int N,Runner runners[], int arrangement[],int pos, bool used[],double average, bool &found){
    if(pos == N)
    {
        found = true;

        cout << "\nValid Running Order:\n";
        displayOrder(runners, arrangement, N);

        return;
    }   

    //now we check each runner and check if its valid
    int r = 0;

    while(r < N){
        if(!used[r])
        {
            bool valid = true;

            //last two runners must have stamina >= average
            if(pos >= N-2 && runners[r].stamina < average){
                valid = false;
            }

            //check if consecuitive runners are valid if swapped
            if(valid && pos>0){
                Runner prev = runners[arrangement[pos-1]];
                Runner curr = runners[r];

                //if previous runner cant follow
                if(!canFollow(prev,curr)){
                    valid = false;
                }
                //then current cant follow previous aswell
                else if(canFollow(curr,prev)){
                    valid = false;
                }
            }

            //if its still valid then choose the runner and then go ahead
            if(valid){
                arrangement[pos] = r;
                used[r] = true;

                generateArrangement(N,runners,arrangement,pos+1,used,average,found);

                //backtrack if condition fialed
                used[r] = false;
            }
        }

        r++; //next runner
    }
}

int main()
{
    int N;

    cout << "Enter number of runners: ";
    cin >> N;

    if(N < 2 || N > 100)
    {
        cout << "Invalid number of runners!";
        return 0;
    }

    Runner runners[N];
    int arrangement[N];
    bool used[N] = {false};

    double total = 0;

    // Input and calculate average
    for(int i = 0; i < N; i++)
    {
        cout << "\nRunner " << i + 1 << endl;

        cout << "Enter stamina: ";
        cin >> runners[i].stamina;

        cout << "Enter speed: ";
        cin >> runners[i].speed;

        total += runners[i].stamina;
    }

    double average = total / N;

    cout << "\nAverage stamina: " << average << endl;

    bool found = false;

    generateArrangement(N,runners, arrangement,0, used, average, found);

    if(!found)
        cout << "\nNo valid running order exists.\n";

    return 0;
}