
/*
Task 5: Concert Ticket Numbers

Sort ticket numbers from largest to smallest using Radix Sort.
Collect trays from 9 to 0 after every pass.
*/

#include <iostream>
using namespace std;

int getMax(int arr[], int size)
{
    int max = arr[0];

    for(int i = 1; i < size; i++)
    {
        if(arr[i] > max)
        {
            max = arr[i];
        }
    }

    return max;
}

void display(int arr[], int size)
{
    for(int i = 0; i < size; i++)
    {
        cout << arr[i] << " ";
    }
    cout << endl;
}

void CountSort(int arr[], int size, int div, int pass)
{
    int output[100];
    int count[10] = {0};

    // Count occurrences of each digit
    for(int i = 0; i < size; i++)
    {
        count[(arr[i] / div) % 10]++;
    }

    // Find cumulative positions from 9 to 0
    for(int i = 8; i >= 0; i--)
    {
        count[i] += count[i+1];
    }

    // Place elements in output array
    // Traverse backwards to maintain stability
    for(int i = size-1; i >= 0; i--)
    {
        int digit = (arr[i] / div) % 10;

        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

    // Copy sorted elements back
    for(int i = 0; i < size; i++)
    {
        arr[i] = output[i];
    }

    cout << "\n========== PASS " << pass << " ==========\n";

    // Display all 10 trays
    int bucket[10][100];
    int bucketCount[10] = {0};

    for(int i = 0; i < size; i++)
    {
        int digit = (arr[i] / div) % 10;

        bucket[digit][bucketCount[digit]++] = arr[i];
    }

    for(int i = 9; i >= 0; i--)
    {
        cout << "Tray " << i << ": ";

        for(int j = 0; j < bucketCount[i]; j++)
        {
            cout << bucket[i][j] << " ";
        }

        cout << endl;
    }

    cout << "Array after pass " << pass << ": ";
    display(arr, size);
}

void RadixSort(int arr[], int size)
{
    int m = getMax(arr, size);

    int pass = 1;

    // Start from units, then tens, hundreds, etc.
    for(int div = 1; m/div > 0; div *= 10)
    {
        CountSort(arr, size, div, pass);
        pass++;
    }
}

void displayDuplicates(int arr[], int size)
{
    bool found = false;

    cout << "\nDuplicate ticket numbers: ";

    for(int i = 0; i < size; i++)
    {
        if(i > 0 && arr[i] == arr[i-1])
        {
            continue;
        }

        if(i < size-1 && arr[i] == arr[i+1])
        {
            cout << arr[i] << " ";
            found = true;
        }
    }

    if(!found)
    {
        cout << "None";
    }

    cout << endl;
}

int main()
{
    int size;
    int arr[100];

    cout << "Enter number of tickets: ";
    cin >> size;

    if(size <= 0 || size > 100)
    {
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter " << size << " ticket numbers:\n";

    for(int i = 0; i < size; i++)
    {
        cin >> arr[i];

        if(arr[i] < 100 || arr[i] > 999999)
        {
            cout << "Invalid ticket number";
            return 0;
        }
    }

    cout << "\nBefore Sorting:\n";
    display(arr, size);

    RadixSort(arr, size);

    cout << "\n========== FINAL RESULT ==========\n";

    cout << "Sorted ticket numbers (Descending):\n";
    display(arr, size);

    displayDuplicates(arr, size);

    return 0;
}
