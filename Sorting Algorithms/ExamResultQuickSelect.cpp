
/*
Task 5: Exam Result Board

Find the top K marks using Quick Select.
The first element is the pivot.
Higher marks go to the left.
Equal and lower marks go to the right.
*/

#include <iostream>
using namespace std;

void swapValues(int &a, int &b, int &swaps)
{
    if(&a != &b)
    {
        int temp = a;
        a = b;
        b = temp;
        swaps++;
    }
}

void display(int arr[], int N)
{
    for(int i = 0; i < N; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;
}

int partition(int arr[], int low, int high, int N, int &swaps)
{
    int pivot = arr[low];

    int i = low + 1;

    for(int j = low + 1; j <= high; j++)
    {
        if(arr[j] > pivot)
        {
            swapValues(arr[i], arr[j], swaps);
            i++;
        }
    }

    swapValues(arr[low], arr[i-1], swaps);

    int pivotIdx = i-1;

    cout << "\nPivot: " << pivot;
    cout << "\nFinal position: " << pivotIdx + 1;
    cout << "\nArray: ";
    display(arr, N);

    return pivotIdx;
}

void quickSelect(int arr[], int low, int high, int K, int N, int &swaps, int &skippedGroups)
{
    // Base case
    if(low >= high)
    {
        return;
    }

    int pivotIdx = partition(arr, low, high, N, swaps);

    // Number of elements on the left including pivot
    int leftCount = pivotIdx - low + 1;

    if(leftCount == K)
    {
        // Top K elements are identified

        if(low < pivotIdx)
            skippedGroups++;

        if(pivotIdx < high)
            skippedGroups++;
    }
    else if(leftCount > K)
    {
        // Continue on the left side

        if(pivotIdx < high)
            skippedGroups++;

        quickSelect(arr, low, pivotIdx - 1, K, N,swaps, skippedGroups);
    }
    else
    {
        // Continue on the right side

        if(low < pivotIdx)
            skippedGroups++;

        quickSelect(arr, pivotIdx + 1, high,K - leftCount, N, swaps, skippedGroups);
    }
}

int main()
{
    int N, K;
    int arr[100];

    cout << "Enter number of students: ";
    cin >> N;

    if(N <= 0 || N > 100)
    {
        cout << "Invalid N";
        return 0;
    }

    cout << "Enter student marks:\n";

    for(int i = 0; i < N; i++)
    {
        cin >> arr[i];

        if(arr[i] < 0 || arr[i] > 100)
        {
            cout << "Invalid marks";
            return 0;
        }
    }

    cout << "Enter K: ";
    cin >> K;

    if(K < 1 || K > N)
    {
        cout << "Invalid K";
        return 0;
    }

    int swaps = 0;
    int skippedGroups = 0;

    quickSelect(arr, 0, N-1, K, N, swaps, skippedGroups);

    cout << "\n========== RESULT ==========\n";

    cout << "Top " << K << " marks: ";

    for(int i = 0; i < K; i++)
    {
        cout << arr[i] << " ";
    }

    cout << "\nTotal swaps: " << swaps << endl;
    cout << "Groups skipped: " << skippedGroups << endl;

    return 0;
}
