#include <iostream>
using namespace std;

class TwoStacks {
private:
    int* arr;
    int size;
    int top1;
    int top2;

public:
    TwoStacks(int n) {
        size = n;
        arr = new int[n];
        top1 = -1; //from the start
        top2 = size;  //from the last
    }

    ~TwoStacks() {
        delete[] arr;
    }

    // Push 'NUM' into stack1
    void push1(int NUM) {
        //we check if there is space between top 1 and top 2
        if (top1 >= top2 - 1) {
            cout << "Stack Overflow in Stack 1" << endl;
            
        } else {
            arr[++top1] = NUM;
        }
    }

    // Push 'NUM' into stack2
    void push2(int NUM) {
        // Check for space between top1 and top2
        if (top1 >= top2 - 1) {
            cout << "Stack Overflow in Stack 2" << endl;
        } else {
            arr[--top2] = NUM;
        }
    }

    // pop out from stack 1
    int pop1() {
        if (top1 < 0) {
              cout<<"Stack 1 Underflow...\n";
            return -1; 
        } else {
            int poppedValue = arr[top1];
            top1--;
            return poppedValue;
        }
    }

    // pop out from stack 2
    int pop2() {
        if (top2 >= size) {
            cout<<"Stack 2 Overflow...\n";
            return -1;
        } else {
            int poppedValue = arr[top2];
            top2++;
            return poppedValue;
        }
    }
};

int main() {
    TwoStacks ts(10); // Array size of 10

    ts.push1(5);
    ts.push1(10);
    ts.push2(20);
    ts.push2(30);

    cout << "Popped element from stack1: " << ts.pop1() << endl; // Returns 10
    cout << "Popped element from stack2: " << ts.pop2() << endl; // Returns 30
    cout << "Popped element from stack1: " << ts.pop1() << endl; // Returns 5
    cout << "Popped element from stack1: " << ts.pop1() << endl; // Underflow -> Returns -1

    return 0;
}