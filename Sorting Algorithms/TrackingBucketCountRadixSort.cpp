/*Task 3: Courier Tracking Codes

October 14, 2026 Lab 07 – Advance Sorting
Student Name: ___________________________ Roll No: ________________ Section: BCS-3E

Prepared By: Ms. Izzah Salam 2
A courier company gives each parcel a tracking code. Codes are positive whole numbers with 1
to 5 digits, so some codes are shorter than others. The company wants all codes in increasing
order.
The clerk does not compare two codes directly. Instead, he uses 10 boxes, numbered 0 to 9. He
first puts every code into a box using its last digit. Then he takes the codes out, box 0 first and
box 9 last, and keeps their order inside each box. He repeats this using the next digit to the left,
and continues until all digits are used.
Write a program that:
1. Takes N codes as input.
2. Finds the largest code and uses it to decide how many rounds are needed.
3. Prints the content of all 10 boxes after each round.
4. Prints the code list after each round.
5. Prints the final sorted list and any code that appears more than once.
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

void CountSort(int arr[],int size, int div,int pass){
    int output[100];
    int count[10] = {0};

    for(int i = 0 ; i<size; i++){
        count[(arr[i]/div) % 10]++;
    }
    
    for(int i = 1 ; i < 10 ; i++){
        count[i] += count[i-1];
    }

    for(int i = size- 1 ; i>=0; i--){
        int digit = (arr[i]/div) %10;

        output[count[digit] - 1] = arr[i];
        count[digit]--;
    }

     // Copy sorted elements back
    for(int i = 0; i < size; i++)
    {
        arr[i] = output[i];
    }
    
    cout<<"\n===Pass: "<<pass<<" ====\n";
    int bucket[10][100];
    int bucketCount[10] = {0};

    for(int i = 0 ; i < size ; i++)
    {
        int digit = (arr[i]/div)%10;

        bucket[digit][bucketCount[digit]++] = arr[i];
        
    }

    for(int i = 0; i < 10; i++)
    {
        cout << "Bucket " << i << ": ";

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

    cout << "\nDuplicate codes: ";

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

    cout << "Enter the size of the array: ";
    cin >> size;

    if(size <= 0 || size > 100)
    {
        cout << "Invalid size";
        return 0;
    }

    cout << "Enter " << size << " tracking codes:\n";

    for(int i = 0; i < size; i++)
    {
        cin >> arr[i];

        if(arr[i] <= 0 || arr[i] > 99999)
        {
            cout << "Invalid tracking code";
            return 0;
        }
    }

    cout << "\nBefore Sorting:\n";
    display(arr, size);

    RadixSort(arr, size);

    cout << "\n========== FINAL RESULT ==========\n";

    cout << "Sorted tracking codes:\n";
    display(arr, size);

    displayDuplicates(arr, size);

    return 0;
}