
#include <iostream>
using namespace std;

int merge(int arr[], int low, int mid, int high)
{
    int temp[1000];
    int i = low;
    int j = mid + 1;
    int k = 0;

    int count = 0;

    while (i <= mid && j <= high)
    {
        if (arr[i] <= arr[j])
        {
            temp[k] = arr[i];
            i++;
        }
        else
        {
            temp[k] = arr[j];
            j++;

            count += (mid - i + 1);
        }

        k++;
    }

    while (i <= mid)
    {
        temp[k] = arr[i];
        i++;
        k++;
    }

    while (j <= high)
    {
        temp[k] = arr[j];
        j++;
        k++;
    }

    for (int x = 0; x < k; x++)
    {
        arr[low + x] = temp[x];
    }

    return count;
}

int mergeSort(int arr[], int low, int high)
{
    int count = 0;

    if (low < high)
    {
        int mid = (low + high) / 2;

        count += mergeSort(arr, low, mid);
        count += mergeSort(arr, mid + 1, high);

        count += merge(arr, low, mid, high);
    }

    return count;
}

int main()
{
    int n;

    cout << "Enter size: ";
    cin >> n;

    int arr[1000];

    cout << "Enter array elements: ";

    for (int i = 0; i < n; i++)
    {
        cin >> arr[i];
    }

    int inversions = mergeSort(arr, 0, n - 1);

    cout << "Total inversions: " << inversions << endl;

    return 0;
}
