/*
City Hospital keeps a list of patients. Each patient has a name, an urgency score (1 to 100) and
an arrival time. The doctor wants the list ordered with the highest urgency first.
The hospital has a strict working rule. The list must be cut into two halves again and again, until
each part has only one patient. Then the parts are joined back together, two at a time, so that
every joined part is in the correct order.
If two patients have the same urgency score, the patient who arrived earlier must stay ahead.
Write a program that:
1. Takes N patients as input and stores them.
2. Prints every cut (which patients are in the left part and the right part).
3. Prints every join, showing the result after it.
4. Counts and prints the total number of comparisons made between patients.
5. Prints the final list and the name of the patient who is first to see the doctor.
*/

#include <iostream>
using namespace std;

class Patient{
    public:
        string name;
        int urgency;
        int arrival;
};

void display(Patient p[],int low,int high)
{
    for(int i= low ; i<=high ; i ++ )
    {
        cout<<p[i].name<<" ("<<p[i].urgency<<") -"<<p[i].arrival<<" \n";
    }
    
}

void merge(Patient p[],int low, int mid,int high,int&comparisions)
{
    int size = high - low  +1;
    int i = low;
    int j = mid+1;
    int k = 0;

    Patient temp[size];

    while(i<=mid && j<=high)
    {
        comparisions++;
        if(p[i].urgency == p[j].urgency){
            if(p[i].arrival < p[j].arrival){
                temp[k++] = p[i++];
            }
            else{
                temp[k++] = p[j++];
            }
        }

        else if(p[i].urgency < p[j].urgency)
        {
            temp[k++] = p[j++];
        }
        else{
            temp[k++] = p[i++];
        }
    }

    //copy the rest
    while(i<=mid){
        temp[k++] = p[i++];
    }
    while(j<=high){
        temp[k++] = p[j++];
    }

    for(int i = 0 ; i < size; i++)
    {
        p[low+i] = temp[i];
    }

    cout<<"After Joining: \n";
    display(p,low,high);
}

void mergeSort(Patient p[],int low, int high,int &comparisions)
{
    if(low>=high){
        return;
    }
    int mid =low + (high-low)/2;
    
    //display left
    cout<<"LEFT PART: \n";
    display(p,low,mid);
    
    //display right
    cout<<"RIGHT PART: \n";
    display(p,mid+1,high);

    mergeSort(p,low,mid,comparisions);
    mergeSort(p,mid+1,high,comparisions);
    merge(p,low,mid,high,comparisions);
}

int main()
{
    int N;

    cout << "Enter number of patients: ";
    cin >> N;

    if (N <= 0 || N > 100) {
        cout << "Invalid number of patients.";
        return 0;
    }

    Patient patients[100];

    for (int i = 0; i < N; i++) {
        cout << "\nEnter patient " << i + 1 << " name: ";
        cin >> patients[i].name;

        cout << "Enter urgency (1-100): ";
        cin >> patients[i].urgency;

        cout << "Enter arrival time: ";
        cin >> patients[i].arrival;
    }

    int comparisions = 0;

    mergeSort(patients,0,N-1,comparisions);

    cout<<"\n===Final List====\n";
    display(patients,0,N-1);


    cout << "\nTotal comparisons: " << comparisions << endl;

    cout << "First patient to see the doctor: "<< patients[0].name << endl;
   
}