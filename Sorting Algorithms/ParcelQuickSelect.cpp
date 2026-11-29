/*
Task 2: Warehouse Parcel Check
A warehouse has N parcels in a row, and each parcel has a weight. The manager wants the
parcels arranged from lightest to heaviest.
The worker follows this method:
 She takes the last parcel of the current group as the “reference parcel”.
 She moves all lighter parcels to its left side and all heavier parcels to its right side.
 A parcel with the same weight as the reference parcel goes to the left side.
 The reference parcel is now in its correct final place. She repeats the same steps
separately for the left group and the right group.
The manager also gives a number K. He only wants to know the K-th lightest parcel. So the
worker must stop working on a group as soon as she knows the answer cannot be inside it.
Write a program that:
1. Takes N weights and the number K as input.
2. Prints the array after every reference parcel is placed, with its final position.
3. Counts and prints the total number of swaps.
4. Prints the K-th lightest weight.
5. Prints how many groups were skipped because they could not contain the answer.

*/

#include <iostream>
using namespace std;

void swapValues(int &a, int &b,int& swaps)
{
    if(&a != &b)
    {
        int temp = a;
        a = b;
        b = temp;
        swaps++;
    }
}

int medianOfThree(int arr[],int low,int high,int&swaps)
{
    int mid = low + (high-low)/2;

    if(arr[low]>arr[mid]){
        swapValues(arr[low],arr[mid],swaps);
    }
    if(arr[low]>arr[high]){
        swapValues(arr[low],arr[high],swaps);
    }
    if(arr[mid]>arr[high]){
        swapValues(arr[high],arr[mid],swaps);
    }

    return mid;
}

void display(int arr[], int N)
{
    for(int i = 0; i < N; i++)
    {
        cout << arr[i] << " ";

    }

    cout << endl;
}

int parition(int arr[],int low,int high,int N, int&swaps){
    int idx = medianOfThree(arr,low,high,swaps);

    swapValues(arr[idx],arr[high],swaps);

    int pivot = arr[high];
    int i = low-1;

    for(int j=low ; j<high ; j++){
        if(arr[j] <= pivot){
            i++;
            swapValues(arr[i],arr[j],swaps);
        }
    }

    swapValues(arr[i+1],arr[high],swaps);
    int pivotIdx = i+1;

    cout << "\nPivot: " << pivot;
    cout << "\nFinal position: " << pivotIdx + 1;
    cout << "\nArray: ";
    display(arr, N);

    return pivotIdx;

}

int quickSelect(int arr[],int low,int high, int K, int N,int& swaps,int &skippedGroups)
{
    //base case 
    if(low == high){
        return arr[low];
    }

    int pivotIdx = parition(arr,low,high,N,swaps);

    if(pivotIdx == K-1)
    {
        if(low < pivotIdx)
            skippedGroups++;

        if(pivotIdx < high)
            skippedGroups++;

        return arr[pivotIdx];
    }
    else if(K-1 < pivotIdx){
        //left side 
        if(pivotIdx < high){
            skippedGroups++;
        }
        return quickSelect(arr,low,pivotIdx-1,K,N,swaps, skippedGroups);
    }
    else{
          //right side 
        if(low < pivotIdx){
            skippedGroups++;
        }
        return quickSelect(arr,pivotIdx+1,high,K,N,swaps, skippedGroups);      
    }
}

int main()
{
    int N, K;
    int arr[100];

    cout << "Enter number of parcels: ";
    cin >> N;

    if(N <= 0 || N > 100)
    {
        cout << "Invalid N";
        return 0;
    }

    cout << "Enter parcel weights:\n";

    for(int i = 0; i < N; i++)
        cin >> arr[i];

    cout << "Enter K: ";
    cin >> K;

    if(K < 1 || K > N)
    {
        cout << "Invalid K";
        return 0;
    }

    int swaps=0,skippedGroups=0;
    int answer = quickSelect(arr, 0, N - 1, K, N,swaps,skippedGroups);

    cout << "\n========== RESULT ==========\n";

    cout << "K-th lightest parcel: " << answer << endl;
    cout << "Total swaps: " << swaps << endl;
    cout << "Groups skipped: " << skippedGroups << endl;
}