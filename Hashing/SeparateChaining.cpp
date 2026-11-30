/*
Question 1: The Social Media &quot;Hot Topic&quot; Tracker (Separate Chaining)
Scenario: You are building a system to track &quot;trending&quot; hashtags on a social media platform.
Because millions of users can use the same hashtag, collisions are very frequent. You must use
Separate Chaining to handle these collisions. Task:
1. Create a hash table where the key is the hashtag (converted to an integer) and the value is the
number of times it has been used.
2. Use a linked list at each index to store multiple hashtags that hash to the same spot.
3. Complex Twist: Implement a function that finds the &quot;Longest Chain&quot; in your table. If any
chain becomes longer than 5 nodes, your code should print a &quot;System Overload&quot; warning, as
this means your hash function is not distributing data well.
4. Provide functions to insert a new tag, search for a tag&#39;s count, and remove a tag if it is
banned.
*/

#include <iostream>
#include <string>
using namespace std;

class HashTable
{
    struct Node
    {
        string tag;
        int count;
        Node* next;

        Node(string t)
        {
            tag = t;
            count = 1;
            next = NULL;
        }
    };

    Node** table;
    int size;

    // Convert hashtag into an integer hash index
    int Hash(string tag)
    {
        int sum = 0;

        for (int i = 0; i < tag.length(); i++)
        {
            sum = (sum * 31 + tag[i]) % size;
        }

        return sum;
    }

    public:
        HashTable(int s)
        {
            size = s;
            table = new Node*[size];

            for (int i = 0; i < size; i++)
            {
                table[i] = NULL;
            }
        }

        // Insert a hashtag or increase its usage count
        void insert(string tag)
        {
            int index = Hash(tag);
            Node* temp = table[index];

            while (temp != NULL)
            {
                if (temp->tag == tag)
                {
                    temp->count++;
                    cout << tag << " usage count updated: "
                        << temp->count << endl;
                    return;
                }

                temp = temp->next;
            }

            Node* newNode = new Node(tag);
            newNode->next = table[index];
            table[index] = newNode;

            cout << tag << " inserted successfully." << endl;
            longestChain();
        }

        // Search for a hashtag
        void search(string tag)
        {
            int index = Hash(tag);
            Node* temp = table[index];

            while (temp != NULL)
            {
                if (temp->tag == tag)
                {
                    cout << tag << " used "
                        << temp->count << " times." << endl;
                    return;
                }

                temp = temp->next;
            }

            cout << tag << " not found." << endl;
        }

        // Remove a banned hashtag
        void remove(string tag)
        {
            int index = Hash(tag);
            Node* temp = table[index];
            Node* prev = NULL;

            while (temp != NULL)
            {
                if (temp->tag == tag)
                {
                    if (prev == NULL)
                    {
                        table[index] = temp->next;
                    }
                    else
                    {
                        prev->next = temp->next;
                    }

                    delete temp;

                    cout << tag << " has been removed." << endl;
                    longestChain();
                    return;
                }

                prev = temp;
                temp = temp->next;
            }

            cout << tag << " not found." << endl;
        }

        // Find the longest chain
        void longestChain()
        {
            int maxLength = 0;

            for (int i = 0; i < size; i++)
            {
                int count = 0;
                Node* temp = table[i];

                while (temp != NULL)
                {
                    count++;
                    temp = temp->next;
                }

                if (count > maxLength)
                {
                    maxLength = count;
                }
            }

            cout << "Longest Chain: " << maxLength << endl;

            if (maxLength > 5)
            {
                cout << "System Overload! Poor hash distribution."
                    << endl;
            }
        }

        // Display the complete hash table
        void display()
        {
            cout << "\nHash Table:\n";

            for (int i = 0; i < size; i++)
            {
                cout << i << " -> ";
                Node* temp = table[i];

                while (temp != NULL)
                {
                    cout << "[" << temp->tag
                        << ", Count: " << temp->count << "] -> ";
                    temp = temp->next;
                }

                cout << "NULL" << endl;
            }
        }

        ~HashTable()
        {
            for (int i = 0; i < size; i++)
            {
                Node* temp = table[i];

                while (temp != NULL)
                {
                    Node* del = temp;
                    temp = temp->next;
                    delete del;
                }
            }

            delete[] table;
        }
};

int main()
{
    HashTable h(10);

    h.insert("#coding");
    h.insert("#gaming");
    h.insert("#coding");
    h.insert("#sports");
    h.insert("#music");
    h.insert("#technology");

    h.search("#coding");
    h.remove("#gaming");

    h.longestChain();
    h.display();

    return 0;
}