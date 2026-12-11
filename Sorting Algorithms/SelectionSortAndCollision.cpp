#include <iostream>
using namespace std;

class Interval{
    public:
        int si;
        int fi;
};

int main(){

    Interval IntervalArray[5] =
    {
        {2, 4},
        {5, 9},
        {10, 12},
        {3, 9},
        {7, 11}
    };

    int SortedIntervals[5];
    int NoOfConflictsInSortedIntervals[5];

    for(int i = 0 ; i < 5 ;i++){
        SortedIntervals[i] = i;
    }

    //sort the index
    for(int i = 0 ; i < 5; i++){
        int minIndex = i;

        for(int j = i + 1 ; j < 4 ; j ++){
            int duration1 = IntervalArray[minIndex].fi - IntervalArray[minIndex].si;
            int duration2 = IntervalArray[j].fi - IntervalArray[j].si;

            if(duration2 < duration1){
                minIndex = j;
            }
        }

        swap(SortedIntervals[minIndex],SortedIntervals[i]);
    }

    //Now calculate conflicts
    for(int i = 0 ; i <  5 ; i++){
        //from sorted array
        int curr = SortedIntervals[i];
        
        int count = 0;

        for(int j = 0 ; j  < 5 ; j++){
            int other =j;
            if(other != curr){
                int s1 = IntervalArray[curr].si;
                int f1 = IntervalArray[curr].fi;
                int s2 = IntervalArray[other].si;
                int f2 = IntervalArray[other].fi;

                if(s1 <= s2 && f1 <= f2){
                    count++;
                }
            }
        }
        NoOfConflictsInSortedIntervals[i] = count;
    }

    cout << "SortedIntervals: ";

    for (int i = 0; i < 5; i++)
    {
        cout << SortedIntervals[i] << " ";
    }

    cout << "\nNoOfConflictsInSortedIntervals: ";

    for (int i = 0; i < 5; i++)
    {
        cout << NoOfConflictsInSortedIntervals[i] << " ";
    }

}