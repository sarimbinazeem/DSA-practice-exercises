
#include <iostream>
using namespace std;

class Player{
    public:
        string name;
        int runs;
        int matches;
};

void display(Player p[], int low, int high)
{
    for(int i = low; i <= high; i++)
    {
        cout << p[i].name << " (" << p[i].runs << ") - Matches: " << p[i].matches << endl;
    }
}

void merge(Player p[], int low, int mid, int high, int &comparisons, int &matchTies)
{
    int size = high - low + 1;

    int i = low;
    int j = mid + 1;
    int k = 0;

    Player temp[100];

    while(i <= mid && j <= high)
    {
        comparisons++;

        // Compare runs first
        if(p[i].runs > p[j].runs)
        {
            temp[k++] = p[i++];
        }
        else if(p[i].runs < p[j].runs)
        {
            temp[k++] = p[j++];
        }

        // If runs are equal, compare matches
        else
        {
            matchTies++;

            if(p[i].matches < p[j].matches)
            {
                temp[k++] = p[i++];
            }
            else if(p[i].matches > p[j].matches)
            {
                temp[k++] = p[j++];
            }
            else
            {
                // Both runs and matches are equal.
                // Keep original order (stable sorting).
                temp[k++] = p[i++];
            }
        }
    }

    // Copy remaining players
    while(i <= mid)
    {
        temp[k++] = p[i++];
    }

    while(j <= high)
    {
        temp[k++] = p[j++];
    }

    // Copy temporary array back
    for(int i = 0; i < size; i++)
    {
        p[low + i] = temp[i];
    }

    cout << "\nAfter Joining:\n";
    display(p, low, high);
}

void mergeSort(Player p[], int low, int high, int &comparisons, int &matchTies)
{
    if(low >= high)
    {
        return;
    }

    int mid = low + (high - low) / 2;

    // Display left part
    cout << "\nLEFT PART:\n";
    display(p, low, mid);

    // Display right part
    cout << "\nRIGHT PART:\n";
    display(p, mid + 1, high);

    mergeSort(p, low, mid, comparisons, matchTies);

    mergeSort(p, mid + 1, high, comparisons, matchTies);

    merge(p, low, mid, high, comparisons, matchTies);
}

int main()
{
    int N;

    cout << "Enter number of players: ";
    cin >> N;

    if(N <= 0 || N > 100)
    {
        cout << "Invalid number of players.";
        return 0;
    }

    Player players[100];

    for(int i = 0; i < N; i++)
    {
        cout << "\nEnter player " << i + 1 << " name: ";
        cin >> players[i].name;

        cout << "Enter total runs: ";
        cin >> players[i].runs;

        cout << "Enter matches played: ";
        cin >> players[i].matches;
    }

    int comparisons = 0;
    int matchTies = 0;

    mergeSort(players, 0, N - 1, comparisons, matchTies);

    cout << "\n========== FINAL RANKING ==========\n";

    display(players, 0, N - 1);

    cout << "\nTotal comparisons: " << comparisons << endl;

    cout << "Ties decided using matches played: "<< matchTies << endl;

    return 0;
}
