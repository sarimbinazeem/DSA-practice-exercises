/*
Question 2: The Automated Warehouse Locker System (Linear Probing)
Scenario: A giant warehouse uses a hash table to assign locker numbers to delivery packages based
on their Package ID. The warehouse has a fixed number of lockers, and they use Linear Probing to
find the next available space when a collision occurs. Task:
1. Implement a hash table using an array where the index is ID % table_size.
2. If a locker is full, the system must check the next index (i + 1) % table_size until an
empty one is found.
3. Complex Twist: When a package is picked up (deleted), you cannot simply leave the slot
empty, or the search function for other packages might break. You must implement a &quot;Lazy
Deletion&quot; logic where you mark a slot as &quot;deleted&quot; so the search algorithm knows to keep
looking past it.
4. Track the total number of &quot;probes&quot; (jumps) made during each insertion to monitor for
clustering.
*/

#include <iostream>
using namespace std;

class HashTable
{
    int* table;
    int* status;
    int size;

public:
    HashTable(int s)
    {
        size = s;
        table = new int[size];
        status = new int[size];

        for (int i = 0; i < size; i++)
        {
            status[i] = 0; // 0 = Empty
        }
    }

    int Hash(int id)
    {
        return id % size;
    }

    // Insert package using Linear Probing
    void insert(int id)
    {
        int index = Hash(id);
        int deletedIndex = -1;
        int probes = 0;

        for (int i = 0; i < size; i++)
        {
            int current = (index + i) % size;
            probes++;

            if (status[current] == 1)
            {
                if (table[current] == id)
                {
                    cout << "Package already exists." << endl;
                    cout << "Probes: " << probes << endl;
                    return;
                }
            }
            //deleted slot
            else if (status[current] == 2)
            {
                if (deletedIndex == -1)
                {
                    deletedIndex = current;
                }
            }
            else if (status[current] == 0)
            {
                //if we found a deleted slot we use that deleted slot instead
                if (deletedIndex != -1)
                {
                    current = deletedIndex;
                }

                table[current] = id;
                status[current] = 1;

                cout << id << " inserted at index "<< current << endl;
                cout << "Total Probes: " << probes << endl;
                return;
            }
        }

        // If no empty slot exists, use a deleted slot
        if (deletedIndex != -1)
        {
            table[deletedIndex] = id;
            status[deletedIndex] = 1;

            cout << id << " inserted at index "
                 << deletedIndex << endl;
            cout << "Total Probes: " << probes << endl;
        }
        else
        {
            cout << "Warehouse Full!" << endl;
            cout << "Total Probes: " << probes << endl;
        }
    }

    // Search for a package
    void search(int id)
    {
        int index = Hash(id);

        for (int i = 0; i < size; i++)
        {
            int current = (index + i) % size;

            //if empty we stop finding
            if (status[current] == 0)
            {
                cout << "Package not found." << endl;
                return;
            }

            if (status[current] == 1 &&table[current] == id)
            {
                cout << "Package " << id
                     << " found at index "
                     << current << endl;
                return;
            }

            // If deleted, continue searching
        }

        cout << "Package not found." << endl;
    }

    // Delete using Lazy Deletion
    void remove(int id)
    {
        int index = Hash(id);

        for (int i = 0; i < size; i++)
        {
            int current = (index + i) % size;

            if (status[current] == 0)
            {
                cout << "Package not found." << endl;
                return;
            }

            if (status[current] == 1 &&table[current] == id)
            {
                status[current] = 2;

                cout << "Package " << id
                     << " deleted successfully." << endl;
                return;
            }
        }

        cout << "Package not found." << endl;
    }

    // Display hash table
    void display()
    {
        cout << "\nWarehouse Lockers:\n";

        for (int i = 0; i < size; i++)
        {
            cout << i << " -> ";

            if (status[i] == 0)
            {
                cout << "Empty";
            }
            else if (status[i] == 2)
            {
                cout << "Deleted";
            }
            else
            {
                cout << table[i];
            }

            cout << endl;
        }
    }

    ~HashTable()
    {
        delete[] table;
        delete[] status;
    }
};

int main()
{
    HashTable h(7);

    h.insert(10);
    h.insert(17);
    h.insert(24);
    h.insert(31);

    h.display();

    cout << "\nSearching:\n";
    h.search(24);

    cout << "\nDeleting:\n";
    h.remove(17);
    h.display();

    cout << "\nSearching after deletion:\n";
    h.search(24);

    cout << "\nInserting another package:\n";
    h.insert(38);
    h.display();

    return 0;
}