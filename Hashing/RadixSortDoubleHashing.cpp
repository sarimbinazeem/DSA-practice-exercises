/*
Task 01: [20 Marks]
Babar memorizes vocabulary words and keeps a record of them. To check quickly whether a
word is already memorized, he wants to store his record in a hash table. He has already
memorized these 10 words: Kindness, Politeness, Understandable, Empathy, Knowledge,
Gratitude, Patience, Righteous, Appreciate, Easy.
Requirements:
1. Table setup: Create a hash table of initial size 20. Collisions must be resolved using double
hashing (open addressing), so each slot stores at most one word.
2. Hash function: Let S be the sum of the digits of your roll number (e.g., for “23K-1001”, S =
7). For a word w, compute the key as key(w) = (sum of ASCII values of all characters in w)
+ S.
 Primary hash: h1(key) = key % tableSize
 Secondary hash: h2(key) = 7 - (key % 7)
 Probe sequence: index(i) = (h1(key) + i*h2(key)) % tableSize, for i = 0, 1, 2, ...
3. Sorting before insertion: Sort the words in ascending order of length using radix sort only.
Words of equal length keep their original order (stable sort). Then insert them into the table
in that sorted order.

4. Resizing: If the load factor (number of words / table size) exceeds 0.7 after an insertion,
resize the table to the next prime number greater than twice the current size and rehash all
existing words into the new table.
Operations to Implement:
1. insert(word)
2. search(word): returns the index and number of probes if found, otherwise “not memorized”
3. display()
5. Display: Print every occupied index of the table with the word stored there, its length, and
the number of probes needed to place it. Also print the table size, the total number of words,
and the current load factor.
6. Test: Search for “Empathy” and “Courage” and report the results.
7. Demonstrate the main function with all the functionalities.
*/

#include <iostream>
#include <string>
using namespace std;

int getMax(string words[],int size){
    int max = 0;

    for(int i = 0 ; i < size ; i++){
        if((int)words[i].length() > max){
            max = words[i].length();
        }
    }

    return max;

}

void countSort(string words[],int size, int div){
    string *temp = new string[size];
    int count[10] = {0};

    for(int i=0 ; i< size ; i++){
        int digit = (words[i].length()/div)%10;
        count[digit]++;
    }

    for(int i=1; i<10 ;i++){
        count[i]  = count[i] + count[i-1];
    }

    for(int i = size-1 ; i>=0 ; i--){
        int digit = (words[i].length()/div)%10;
        temp[count[digit] -1] = words[i];
        count[digit]--;
    }

    for (int i = 0; i < size; i++)
    {
        words[i] = temp[i];
    }

    delete[] temp;
}

void radixSort(string words[],int size)
{
    int max = getMax(words,size);

    for(int div = 1; max/div>0 ; div*=10){
        countSort(words,size,div);
    }
}

bool isPrime(int key){
    if(key < 2){
        return false;
    }
    for(int i = 2 ; i*i <= key; i++){
        if(key % i == 0){
            return false;
        }
        
    }
    return true;
}

int nextPrime(int key){
    while(!isPrime(key)){
        key++;
    }

    return key;
}

int getKey(string word){
    int sum = 0;

    for(int i = 0 ; i < word.length(); i++){
        sum += (int)word[i];
    }

    //null terminator
    sum = sum +23;
    return sum;
}

class HashTable
{
    public:
        int size;
        string*table;  
        bool*occupied;
        int*count;
        int totalWords; 
        HashTable(){
            size = 20;
            totalWords = 0;
            table = new string[size];
            occupied = new bool[size];
            count = new int[size];

            for(int i = 0; i < size; i++){
                occupied[i] = false;
                count[i] = 0;
            }
        }

        int primaryHash(int key){
            return key%size;
        }

        int secondaryHash(int key){
            return 7 - (key%7);
        }

        void resize(){
            int oldSize = size;
            string*oldTable = table;
            bool *oldOccupied = occupied;
            int* oldCount = count;

            int newSize = 2*oldSize;
            newSize = nextPrime(newSize);
            size = newSize;

            table = new string[size];
            occupied = new bool[size];
            count = new int[size];

            for(int i = 0 ; i < size; i++){
                occupied[i] = false;
                count[i] = 0;
            }

            totalWords = 0;
            for(int i = 0 ; i < oldSize ; i++){
                if(oldOccupied[i]){
                    string word = oldTable[i];
                    int key = getKey(word);
                    int h1 = primaryHash(key);
                    int h2 = secondaryHash(key);

                    for(int i = 0 ; i< size ; i++){
                        int index = (h1 + i*h2)%size;
                        if(!occupied[index]){
                            table[index] = word;
                            occupied[index] = true;

                            count[index]  = i +1;
                            totalWords++;
                            break;
                        }
                    }
                }
            }

            delete[] oldTable;
            delete[] oldOccupied;
            delete[] oldCount;
        }

        double getLoadFactor(){
            return (double)totalWords/size;
        }

        void insert(string word){
            int key = getKey(word);
            int h1 = primaryHash(key);
            int h2 = secondaryHash(key);

            //for collission probing
            for(int i = 0 ; i< size ; i++){
                int index = (h1 + i*h2)%size;
                if(!occupied[index]){
                    table[index] = word;
                    occupied[index] = true;

                    count[index] = i+1; //how many collisions it took to get here
                    if(getLoadFactor() > 0.7){
                        resize();
                    }
                    return;
                }
            }
        }

        void search(string word){
            int key = getKey(word);
            int h1 = primaryHash(key);

            int h2 = 7 - (key % 7);

                for (int i = 0; i < size; i++)
                {
                    int index = (h1 + i * h2) % size;

                    if (!occupied[index])
                    {
                        cout << word << ": Not memorized" << endl;
                        return;
                    }
                    if (table[index] == word)
                    {
                        cout << word<< ": Found at index " << index<< " after " << i + 1<< " jumps." << endl;

                        return;
                    }                 

                }
                cout << word << ": Not memorized" << endl;
        }

        void display()
        {
            cout << "\nHASH TABLE\n";

            for (int i = 0; i < size; i++)
            {
                if (occupied[i])
                {
                    cout << "Index: " << i<< " )  Word: " << table[i]<< " , Length: " << table[i].length()<< " , Jumps: " << count[i]<< endl;
                }
            }

            cout << "\nTable Size: " << size << endl;
            cout << "Total Words: " << totalWords << endl;
            cout << "Load Factor: "<< (double)totalWords / size << endl;
        }
        ~HashTable(){
            delete[] table;
            delete[] occupied;
            delete[] count;
        }
};

int main()
{
    string words[10] = {
        "Kindness", "Politeness", "Understandable", "Empathy",
        "Knowledge", "Gratitude", "Patience", "Righteous",
        "Appreciate", "Easy"
    };

    cout << "Original Words:" << endl;

    radixSort(words, 10);

    cout << "Radix Sort Completed" << endl;

    HashTable ht;

    cout << "Hash Table Created" << endl;

    for(int i = 0; i < 10; i++){
        cout << "Inserting: " << words[i] << endl;
        ht.insert(words[i]);
    }

    cout << "Insertion Completed" << endl;

    ht.display();

    ht.search("Empathy");
    ht.search("Courage");

    return 0;
}