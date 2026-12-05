/*
Task 03: [20 Marks]
FAST-NUCES is managing its course enrollments through an online system. Each course has a
unique course code, and the students enrolled in each course are maintained under that code. As
the number of courses increases, efficiently storing and retrieving course information becomes
increasingly important. Sarah, the university&#39;s database administrator, decides to implement a
Hash Table using Separate Chaining to manage course enrollments efficiently.
The following courses and their enrolled students are provided:

S.N
o
Course
Code

Enrolled Students
1 CS1001 Ali, Maria
2 CS102 Hassan
3 CS103 Basheer, Kamran
4 CS104 Abdullah, Ayesha, Sana
5 CS105 Fatima, Saleem, Saif,
Aftab
6 CS502 Talha, Khalid

Requirements:
1. Hash Table Implementation:
 Implement a hash table using a dynamically allocated array of size 7.
 Each index of the hash table should maintain a linked list to handle collisions using
the Separate Chaining technique.
 Each linked list node should store the course code, the names of enrolled students, the
total number of enrolled students, and a pointer to the next node.

2. Hash Function:
 Calculate the hash key for each course code by summing all the digits present in the
course code:
For example: CS101: (1+0+1=2)
Use the hash function to determine the initial index: [h(key)=key % tableSize]

3. Sorting Before Insertion:
Before inserting the courses into the hash table, sort them in ascending order based on the
total number of students enrolled in each course.
 Use Quick Sort only for sorting.

 Courses having the same number of enrolled students may appear in any order.
4. Dynamic Resizing:
The hash table must support dynamic resizing.
 After every insertion, calculate the load factor.
 If the load factor exceeds 0.7, resize the hash table to the next prime number greater
than twice its current size and rehash all existing courses into the newly created hash
table.

5. Operation to Implement:

 insert(courseCode, studentsNames, studentCount): Inserts a course and its
enrolled students into the hash table.
 display(): Displays all occupied and empty indices of the hash table, including
the course codes, enrolled student names, and number of nodes at each index.

6. Final Display:
Display the following information:
 Each index of the hash table.
 Course codes stored at each index.
 Names of students enrolled in each course.
 Total number of nodes at each index.
 Current hash table size.
 Total number of courses stored.
 Current load factor.
Write a complete C++ program to implement the above course enrollment management system.
Your solution must use Separate Chaining for collision resolution, Quick Sort for sorting, and
dynamic resizing for hash table expansion.
*/

#include <iostream>
#include <string>
using namespace std;

class Node
{
    public:   
        string courseCode;
        string *students;
        int studentCount;
        Node*next;

        Node()
        {
            courseCode = "";
            students = NULL;
            studentCount = 0;
            next = NULL;
        }      
};

//initiliazes
void setCourse(Node& course, string code, string names[], int count)
{
    course.courseCode = code;
    course.studentCount = count;
    course.students = new string[count];

    for(int i = 0; i < count; i++)
    {
        course.students[i] = names[i];
    }
}

//QUICK SORT
void swapNodes(Node& a, Node& b)
{
    Node temp = a;
    a = b;
    b = temp;
}

int medianOfThree(Node arr[], int low, int high)
{
    int mid = (low + high) / 2;

    if(arr[low].studentCount > arr[mid].studentCount){
        swapNodes(arr[low], arr[mid]);
    }

    if(arr[low].studentCount > arr[high].studentCount)
     {
         swapNodes(arr[low], arr[high]);
     }  

    if(arr[mid].studentCount > arr[high].studentCount){
        swapNodes(arr[mid], arr[high]);
    }

    // Median is now at the middle position
    return mid;
}

int partition(Node arr[],int low, int high){
    int median = medianOfThree(arr,low,high);
    swapNodes(arr[median],arr[high]);
    int pivot = arr[high].studentCount;
    int i = low-1;

    for(int j=low; j< high; j++){
        if(arr[j].studentCount <= pivot)
        {
            i++;
            swapNodes(arr[i], arr[j]);
        }
    }   
    swapNodes(arr[i + 1], arr[high]);

    return i + 1;
}

void quickSort(Node arr[], int low, int high)
{
    if(low>=high) return;

    int pivotIndex = partition(arr,low,high);
    quickSort(arr, low, pivotIndex - 1);
    quickSort(arr, pivotIndex + 1, high);    
}


class HashTable
{
    public:
        Node** table;
        int tableSize;
        int totalCourses;

        HashTable()
        {
            tableSize = 7;
            totalCourses = 0;

            table = new Node*[tableSize];

            for(int i = 0; i < tableSize; i++)
            {
                table[i] = NULL;
            }
        }

        //getting key by summing the ID
        int getKey(string ID){
            int sum = 0;
            for(int i =0 ; i< ID.length(); i++){
                if( ID[i] >= '0' && ID[i] <= '9'){
                    sum += ID[i] - '0';
                }
            }
            return sum;
        }

        int hashFunction(string code)
        {
            return getKey(code) % tableSize;
        }

        bool isPrime(int num)
        {
            if(num < 2)
                return false;

            for(int i = 2; i * i <= num; i++)
            {
                if(num % i == 0)
                    return false;
            }

            return true;
        }

        int nextPrime(int num)
        {
            while(!isPrime(num))
            {
                num++;
            }

            return num;
        } 
        
        double getLoadFactor()
        {
            return (double)totalCourses / tableSize;
        }

        void resize(){
            int oldSize = tableSize;
            int newSize = nextPrime(oldSize*2 +1);


            cout << "\n=== RESIZING ===\n";
            cout << "Old Size: " << oldSize<< endl;
            cout << "New Size: " << newSize << endl;
            tableSize = newSize;
            Node** oldTable = table;
            table = new Node*[tableSize];

            for(int i = 0; i < tableSize; i++)
            {
                table[i] = NULL;
            }

            for(int i = 0 ; i <oldSize; i++){
                //we traverse all index and all the chain of that index
                Node* current = oldTable[i];

                while(current!= NULL){
                    Node*nextNode = current->next;
                    int index = hashFunction(current->courseCode);
                    current->next = NULL;

                    if(table[index] == NULL)
                    {
                        table[index] = current;
                    }
                    else
                    {
                        Node*temp = table[index];
                        while(temp->next != NULL){
                            temp = temp->next;
                        }
                        temp->next = current;
                    }

                    current = nextNode;
                }

            }

            delete[] oldTable;
            cout << "Rehashing completed.\n";

        }

        void insert(string code, string names[], int count){

            Node* newNode = new Node;

            newNode->courseCode = code;
            newNode->studentCount = count;
            newNode->students = new string[count];

            for(int i = 0; i < count; i++)
            {
                newNode->students[i] = names[i];
            }

            newNode->next = NULL;        
            
            //hash index
            int index = hashFunction(code);

            if(table[index] == NULL)
            {
                //insert at the start if nothing exists
                table[index] = newNode;
            }
            else
            {
                //if there are multiple in one index so we go the end and insert
                Node* temp = table[index];

                while(temp->next != NULL)
                {
                    temp = temp->next;
                }
                temp->next = newNode;
            }

            totalCourses++;

            cout << "\nInserted: " << code;
            cout << "\nIndex: " << index;
            cout << "\nLoad Factor: " << getLoadFactor() << endl;

            // Resize if load factor exceeds 0.7
            if(getLoadFactor() > 0.7)
            {
                resize();
            }           
        }

        void display()
        {
            cout << "\n========== HASH TABLE ==========\n";

            for(int i = 0; i < tableSize; i++)
            {
                cout << "\nIndex " << i << ": "<<endl;

                if(table[i] == NULL)
                {
                    cout << "Empty"<<endl;
                }
                else
                {
                    Node* temp = table[i];
                    int nodeCount = 0;

                    while(temp != NULL)
                    {
                        cout << "Course Code: " << temp->courseCode<<endl;
                        cout << " Students: ";

                        for(int j = 0; j < temp->studentCount; j++)
                        {
                            cout << temp->students[j];

                            if(j < temp->studentCount - 1)
                                cout << ", ";
                        }

                        cout << "\nStudent Count: " << temp->studentCount <<endl;

                        nodeCount++;
                        temp = temp->next;
                    }

                    cout << "\n Nodes at this index: " << nodeCount <<endl;
                }

                cout << endl;
            }

            cout << "Table Size: " << tableSize <<endl;
            cout << "Total Courses: " << totalCourses<<endl;
            cout << "Load Factor: " << getLoadFactor() <<endl;
        }

        ~HashTable()
        {
            for(int i = 0; i < tableSize; i++)
            {
                Node* temp = table[i];

                while(temp != NULL)
                {
                    Node* nextNode = temp->next;

                    delete[] temp->students;
                    delete temp;

                    temp = nextNode;
                }
            }

            delete[] table;
        }
};


int main()
{
    Node courses[6];

    string s1[] = {"Sarim", "Aden"};
    string s2[] = {"Batool"};
    string s3[] = {"Zuhair", "Kamran"};
    string s4[] = {"Abdullah", "Ayesha", "Khizar"};
    string s5[] = {"Hammad", "Farees", "Maaz", "Usman"};
    string s6[] = {"Talha", "Waseem"};

    // Initialize courses
    setCourse(courses[0], "CS1001", s1, 2);
    setCourse(courses[1], "CS102", s2, 1);
    setCourse(courses[2], "CS103", s3, 2);
    setCourse(courses[3], "CS104", s4, 3);
    setCourse(courses[4], "CS105", s5, 4);
    setCourse(courses[5], "CS502", s6, 2);

    cout << "Before Sorting:\n";
    for(int i = 0; i < 6; i++)
    {
        cout << courses[i].courseCode<< " - Students: "<< courses[i].studentCount << endl;
    }

    // Sort using Median of Three Quick Sort
    quickSort(courses, 0, 5);

    cout << "\nAfter Sorting:\n";
    for(int i = 0; i < 6; i++)
    {
        cout << courses[i].courseCode<< " - Students: "<< courses[i].studentCount << endl;
    }

    // Create hash table
    HashTable ht;

    // Insert sorted courses
    for(int i = 0; i < 6; i++)
    {
        ht.insert(courses[i].courseCode,courses[i].students,courses[i].studentCount);
    }

    // Display final hash table
    ht.display();

    // Free temporary course array memory
    for(int i = 0; i < 6; i++)
    {
        delete[] courses[i].students;
    }

    return 0;
}