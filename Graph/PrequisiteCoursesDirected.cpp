/*
Task 05: [20 Marks]
A university requires a student to earn at least T credit hours to graduate. Courses form a directed
graph in which an edge (A, B) means course A is a prerequisite of course B. Implement a
program with the following requirements:
1. Course Information
 Each course must have:
o An integer ID.
o Credit hours.
o A type (Core or Elective).
 A course may have several prerequisites.
 A course can only be taken in a semester strictly after all its prerequisites have been
passed.
2. Graduation Requirements
 All core courses must be completed.
 Elective courses are chosen to reach at least T credit hours.
 If a chosen course (core or elective) has prerequisites, those prerequisites must also be
completed, and their credits count toward T.
 Therefore, any prerequisite of a core course is treated as required.
3. Graph Generation
 Take N (the number of courses) as user input.

 Randomly generate an N × N adjacency matrix with:
o No self-loops.
o No cycles.
 To guarantee this, generate edges only from a lower course ID to a higher course ID, so
that no two courses are prerequisites of each other, either directly or through a chain.
 Randomly assign each course:
o Between 1 and L credit hours (L = 8).
o Either Core or Elective type.
 Display all courses with their IDs, credit hours, types, and prerequisites.
 You may assume that the total credits of all courses are at least T.
4. Semester-wise Planning
 Write a function that uses the graph to produce a semester-wise plan that:
o Completes all core courses and their prerequisites.
o Completes at least T credit hours.
o Uses the minimum possible number of semesters.
o Takes no more than L credits in any semester.
 If the core courses and their prerequisites alone exceed T, the total completed credits must
equal that requirement.
 Among all plans that achieve the minimum number of semesters, choose the one with the
fewest total credits above T (i.e., total completed credits minus T).
 If several plans are still tied, any of them is accepted.
5. Output Requirements
 Print each semester with:
o Semester number.
o Course IDs.
o Total credit hours.
 Also display:
o Total credits completed.
o Number of credits above T.
6. Implementation Constraints
 Test the program with N ≤ 12 so that an exact search is feasible.
 You may assume that the total credits of all courses are at least T.
7. Sample Test Case
Input:
 T = 15
 L = 8
 N = 5

Courses:

Cours
e
Type Credit
s
Prerequisit
e
PF Core 5 None
DS Core 4 PF
PST Electiv
e
4 None
AI Core 4 PF
CN Electiv
e
2 None

Expected Output:
 1st Semester: PF, CN (7 credits)
 2nd Semester: DS, AI (8 credits)
Total credits: 15
Credits above T: 0
Note: Your program&#39;s output must use course IDs instead of course names.*/

#include <iostream>
using namespace std;

const int MAX =12;
const int L = 8 ; //LIMIT OF CREDIT hours


class CoursePlanner
{
    public:
        int N,T;
        //here T is required credit hour
        //N is number of courses

        int adj[MAX][MAX];  //adj[i][j] means i is a prequisite of j
        int credits[MAX]; //credit hours of each course
        int core[MAX]; //1 means core ,and 0 means elective
        bool required[MAX]; //if a course has prequisite
        bool selected[MAX]; //to see if this course is selected

        bool done[MAX];

        int currentPlan[MAX][MAX]; //currentPlan[i][j] , ith semester have jth course
        int bestPlan[MAX][MAX];

        int bestSemesterCount;
        int bestTotalCredits;

    public:
        CoursePlanner(int n, int t)
        {
            N = n;
            T = t;
            bestSemesterCount = 100;
            bestTotalCredits = 100000;
            for(int i = 0; i < MAX; i++)
            {
                credits[i] = 0;
                core[i] = 0;
                required[i] = false;
                selected[i] = false;
                done[i] = false;

                for(int j = 0; j < MAX; j++)
                {
                    adj[i][j] = 0;
                    currentPlan[i][j] = 0;
                    bestPlan[i][j] = 0;
                }
            }
        }

        //generating random courses
        void generateCourse(){
            int total =0;
            do{
                total = 0;
                //we generate randomc redit hours and core and random prequisite
                for(int i = 0; i<N ;i++){
                    credits[i] = rand()%8+1;
                    core[i] = rand()%2; //0 or 1
                    total += credits[i];
                }
             }while(total < T); //total credit hour is the limit

             //prequisits
             for(int i =0 ; i<N ;i++)
             {
                for(int j = i+1; j<N; j++){
                    if(rand()%100 <25){
                        adj[i][j] = 1;
                    }
                }
             }
        }

        void display(){
             cout << "\nID\tCredits\tType\t\tPrerequisites\n";
             for(int i = 0 ; i < N ;i++){
                cout<<i+1<<"\t";
                cout<<credits[i]<<"\t";

                if(core[i] == 1){
                    cout<<"Core\t\t";
                }
                else{
                    cout<<"Electives\t";
                }

                //prequisites
                bool found = false;
                for(int j = 0 ; j < N ;j++){
                    if(adj[j][i] == 1)
                    {
                        cout << j + 1 << " ";
                        found = true;
                    }
                }

                if(!found)
                    cout << "None";

                cout << endl;
             }


        }

        void markRequire(int course){
            //already marked
            if(required[course]){
                return;
            }

            required[course] = true;

            for(int i = 0 ; i< N ;i++){
                if(adj[i][course] == 1){
                    //checking for prequisite
                    markRequire(i); //mark all prequisites and prequisites of prequisites
                }
            }
        }

        //we mark all core required
        void findRequired()
        {
            for(int i = 0; i < N; i++)
            {
                if(core[i] == 1)
                {
                    markRequire(i);
                }
            }
        }

        //calculate total credits 
        int calculateCredits()
        {
            int total = 0;

            for(int i = 0; i < N; i++)
            {
                if(selected[i])
                    total += credits[i];
            }

            return total;
        }

        //all prequisites of a selected course should also be selected
        bool checkPrerequisites()
        {
            for(int i = 0; i < N; i++)
            {
                if(selected[i])
                {
                    for(int j = 0; j < N; j++)
                    {
                        if(adj[j][i] == 1 && !selected[j])
                            return false;
                    }
                }
            }

            return true;
        }

        void makePlan(int semester, int remaining)
        {
            // All selected courses are completed
            if(remaining == 0)
            {
                int total = calculateCredits();

                //to update best Plan
                if(semester < bestSemesterCount || (semester == bestSemesterCount && total < bestTotalCredits))
                {
                    bestSemesterCount = semester;
                    bestTotalCredits = total;

                    for(int i = 0; i < MAX; i++)
                    {
                        for(int j = 0; j < MAX; j++)
                        {
                            bestPlan[i][j] = currentPlan[i][j];
                        }
                    }
                }

                return;
            }

            // We cannot improve the existing best plan
            if(semester >= bestSemesterCount)
                return;

            bool ready[MAX] = {false};
            bool group[MAX] = {false};

            // Find courses that can be taken now
            for(int i = 0; i < N; i++)
            {
                if(selected[i] && !done[i])
                {
                    bool possible = true;

                    for(int j = 0; j < N; j++)
                    {
                        if(adj[j][i] == 1 && !done[j])
                            possible = false;
                    }

                    if(possible)
                        ready[i] = true;
                }
            }

            // Try every possible group for this semester
            makeSemester(0, semester, 0, remaining, ready, group);
        }
        void makeSemester(int index, int semester,int semesterCredits, int remaining,bool ready[], bool group[])
        {
            if(index == N)
            {
                // Empty semester is not allowed
                bool empty = true;

                for(int i = 0; i < N; i++)
                {
                    if(group[i])
                        empty = false;
                }

                if(empty)
                    return;

                // Complete the selected group
                for(int i = 0; i < N; i++)
                {
                    if(group[i])
                    {
                        done[i] = true;
                        currentPlan[semester][i] = 1;
                    }
                }

                int takenCount = 0;

                for(int i = 0; i < N; i++)
                {
                    if(group[i])
                        takenCount++;
                }

                makePlan(semester + 1, remaining - takenCount);

                // Undo our choices for backtracking
                for(int i = 0; i < N; i++)
                {
                    if(group[i])
                    {
                        done[i] = false;
                        currentPlan[semester][i] = 0;
                    }
                }

                return;
            }

            // Option 1: Do not take this course this semester
            group[index] = false;
            makeSemester(index + 1, semester,semesterCredits, remaining, ready, group);

            // Option 2: Take this course this semester
            if(ready[index] && semesterCredits + credits[index] <= L)
            {
                group[index] = true;

                makeSemester(index + 1, semester,semesterCredits + credits[index],remaining - 1, ready, group);

                group[index] = false;
            }
        }

        void findBest(int index)
        {
            // All courses have been considered
            if(index == N)
            {
                // All mandatory courses must be selected
                for(int i = 0; i < N; i++)
                {
                    if(required[i] && !selected[i])
                        return;
                }

                // Every prerequisite must also be selected
                if(!checkPrerequisites())
                    return;

                int total = calculateCredits();

                // Must reach at least T credits
                if(total < T)
                    return;

                int requiredCredits = 0;

                for(int i = 0; i < N; i++)
                {
                    if(required[i]) requiredCredits += credits[i];
                }

                // If mandatory credits already exceed T,
                // no additional courses can be selected
                if(requiredCredits > T && total != requiredCredits)
                    return;

                // Try scheduling this selection
                int remaining = 0;

                for(int i = 0; i < N; i++)
                {
                    done[i] = false;

                    if(selected[i])
                        remaining++;
                }

                //schedule the course
                makePlan(0, remaining);

                return;
            }

            //we select current course
            selected[index] = true;
            findBest(index + 1);

            // we remove this coruse and select next course 
            selected[index] = false;
            findBest(index + 1);
        }

        void displayPlan()
        {
            if(bestSemesterCount == 100)
            {
                cout << "\nNo valid plan found.\n";
                return;
            }

            cout << "\nOPTIMAL SEMESTER PLAN\n";

            for(int s = 0; s < bestSemesterCount; s++)
            {
                int total = 0;

                cout << "\nSemester " << s + 1 << ": ";

                for(int i = 0; i < N; i++)
                {
                    if(bestPlan[s][i] == 1)
                    {
                        cout << i + 1 << " ";
                        total += credits[i];
                    }
                }

                cout << "\nTotal Credits: " << total << endl;
            }

            cout << "\nTotal Credits Completed: "<< bestTotalCredits;

            cout << "\nCredits Above T: "<< bestTotalCredits - T;

            cout << "\nTotal Semesters: "<< bestSemesterCount << endl;
        }

        void solve()
        {
            generateCourse();

            display();

            findRequired();

            // Count selected courses is not needed here.
            // findBest will try every possible selection.
            findBest(0);

            displayPlan();
        }
};

int main()
{
    srand(time(0));

    int T, N;

    cout << "Enter required credits (T): ";
    cin >> T;

    cout << "Enter number of courses (N): ";
    cin >> N;

    if(N < 1 || N > MAX || T < 1 || T > N * L)
    {
        cout << "Invalid input.\n";
        return 0;
    }

    CoursePlanner planner(N, T);

    planner.solve();

    return 0;
}
