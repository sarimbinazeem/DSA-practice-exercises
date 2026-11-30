/*

Scenario: A bank assigns vault codes to customers. To make it extremely hard for hackers to predict
where data is stored, the bank uses Double Hashing. Task:
1. Use two different hash functions:
o Hash1(key) = key % table_size
o Hash2(key) = Prime - (key % Prime)
2. When a collision occurs, the step size for the next jump must be determined by the second
hash function: (Hash1 + j * Hash2) % table_size.
3. Complex Twist: Some keys might get stuck in an infinite loop if the step size and table size
are not co-prime. Your code must detect if it has checked more than table_size slots; if so,
it must declare the &quot;Vault Full&quot; and stop searching.*/

#include <iostream>
using namespace std;

class HashTable
{
    int* table;
    int size;
    int prime;

public:
    HashTable(int s, int p)
    {
        size = s;
        prime = p;
        table = new int[size];

        for (int i = 0; i < size; i++)
        {
            table[i] = -1;
        }
    }

    int Hash1(int key)
    {
        return key % size;
    }

    int Hash2(int key)
    {
        return prime - (key % prime);
    }

    void insert(int key)
    {
        int index1 = Hash1(key);
        int step = Hash2(key);

        for (int j = 0; j < size; j++)
        {
            int index = (index1 + j * step) % size;

            if (table[index] == -1)
            {
                table[index] = key;
                cout << key << " inserted at index "
                     << index << endl;
                return;
            }
        }

        cout << "Full! Cannot insert " << key << endl;
    }

    void display()
    {
        cout << "\nHash Table:\n";

        for (int i = 0; i < size; i++)
        {
            cout << i << " -> ";

            if (table[i] == -1)
                cout << "Empty";
            else
                cout << table[i];

            cout << endl;
        }
    }

    ~HashTable()
    {
        delete[] table;
    }
};

int main()
{
    int size = 10;
    int prime = 9;

    HashTable h(size, prime);

    h.insert(18);
    h.insert(29);
    h.insert(40);
    h.insert(51);
    h.insert(62);

    h.display();

    return 0;
}