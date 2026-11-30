// Question 3: The Prime-Sized Theater Booking System (Quadratic Probing)
// Scenario: A luxury theater uses a hash table to manage seat bookings. To prevent the &quot;clustering&quot;
// seen in linear probing, the manager wants you to use Quadratic Probing. Task:
// 1. The table size must be a prime number to ensure the quadratic jumps can eventually find all
// available slots.
// 2. If a collision occurs at index i, check slots using the formula (i + j^2) % table_size
// where j is the probe number (1, 2, 3...).
// 3. Complex Twist: Implement a function that calculates the current Load Factor (number of
// occupied seats / total seats).
// 4. If the Load Factor exceeds 0.5, the system should prevent new bookings and warn that a
// &quot;Rehash&quot; is needed to maintain performance.

#include <iostream>
using namespace std;

class HashTable
{
    int* table;
    int size;
    int occupied;

    bool isPrime(int n)
    {
        if (n < 2)
            return false;

        for (int i = 2; i * i <= n; i++)
        {
            if (n % i == 0)
                return false;
        }

        return true;
    }

    int Hash(int key)
    {
        return key % size;
    }

public:
    HashTable(int s)
    {
        size = s;
        occupied = 0;

        if (!isPrime(size))
        {
            cout << "Table size must be prime!" << endl;
            table = NULL;
            return;
        }

        table = new int[size];

        for (int i = 0; i < size; i++)
        {
            table[i] = -1;
        }
    }

    // Calculate Load Factor
    double loadFactor()
    {
        return (double)occupied / size;
    }

    // Insert booking using Quadratic Probing
    void insert(int key)
    {
        if (table == NULL)
            return;

        int index = Hash(key);

        // Check if booking already exists
        for (int j = 0; j < size; j++)
        {
            int current = (index + j * j) % size;

            if (table[current] == key)
            {
                cout << "Booking already exists." << endl;
                return;
            }

            //vacant
            if (table[current] == -1)
                break;
        }

        // Check projected Load Factor
        double newLoad = (double)(occupied + 1) / size;

        if (newLoad > 0.5)
        {
            cout << "Rehash Needed! New booking rejected."<< endl;
            cout << "Current Load Factor: "<< loadFactor() << endl;
            return;
        }

        // Quadratic Probing
        for (int j = 0; j < size; j++)
        {
            int current = (index + j * j) % size;

            if (table[current] == -1)
            {
                table[current] = key;
                occupied++;

                cout << "Booking " << key<< " inserted at index "<< current << endl;

                cout << "Load Factor: "<< loadFactor() << endl;
                return;
            }
        }

        cout << "No available slot found. Rehash Needed!"
             << endl;
    }

    // Search booking
    void search(int key)
    {
        if (table == NULL)
            return;

        int index = Hash(key);

        for (int j = 0; j < size; j++)
        {
            int current = (index + j * j) % size;

            if (table[current] == -1)
            {
                cout << "Booking not found." << endl;
                return;
            }

            if (table[current] == key)
            {
                cout << "Booking " << key
                     << " found at index "
                     << current << endl;
                return;
            }
        }

        cout << "Booking not found." << endl;
    }

    // Display table
    void display()
    {
        if (table == NULL)
            return;

        cout << "\nTheater Booking Table:\n";

        for (int i = 0; i < size; i++)
        {
            cout << i << " -> ";

            if (table[i] == -1)
                cout << "Empty";
            else
                cout << table[i];

            cout << endl;
        }

        cout << "\nOccupied Seats: " << occupied << endl;
        cout << "Load Factor: "
             << loadFactor() << endl;
    }

    ~HashTable()
    {
        delete[] table;
    }
};

int main()
{
    HashTable h(11);

    h.insert(22);
    h.insert(33);
    h.insert(44);
    h.insert(55);
    h.insert(66);

    cout << "\nSearching:\n";
    h.search(44);

    cout << "\nTrying another booking:\n";
    h.insert(77);

    h.display();

    return 0;
}