/*
A digital lock consists of N positions, where each position can contain a digit from 0 to 9. Write
a recursive program to generate all possible valid lock codes and determine whether a given
target code can be formed. The code must satisfy the following conditions: no digit may be
repeated, the sum of all digits in the code must be equal to a specified target sum, and the first
digit of the code cannot be0. The program should display all valid codes that satisfy these
conditions and indicate whether the given target code is among the generated valid codes. (use
only recursion, no loops).
*/

#include <iostream>
using namespace std;

void readTarget(int N,int target[], int i)
{
    if(i==N) return;

    cout<<"Enter Index "<<i<<": ";
    cin>> target[i];

    readTarget(N,target,i+1);
}

void display(int N, int code[],int i)
{
    if(i==N) return;

    cout<<code[i];

    display(N,code,i+1);  
}

void checkTarget(int N, int code[],int targetCode[],int i , bool &found)
{
    if(i == N){
        found = true;
        return;
    }


    if(code[i] != targetCode[i]){
        return;
    }
    checkTarget(N,code,targetCode,i+1,found);
}

void codeGenerator(int N, int target,int targetCode[],int code[],int i,int sum,bool &found,bool used[]);

void tryDigit(int N, int target,int targetCode[],int code[],int i,int sum,bool &found,int digit,bool used[])
{
    if(digit > 9) return;

    if(i==0 && digit == 0){
        //start with digit = 1
        tryDigit(N, target, targetCode, code, i, sum, found, digit+1, used);
        return;       
    }

    if(!used[digit])
    {
        code[i] = digit;
        used[digit] = true;

        codeGenerator(N, target, targetCode, code, i+1, sum+digit, found, used);

        //if the conditions fail backtrack
        used[digit] = false;
    }

    tryDigit(N, target, targetCode, code, i, sum, found, digit+1, used);    
}

void codeGenerator(int N, int target,int targetCode[],int code[],int i,int sum,bool &found,bool used[])
{
    if(i == N)
    {
        //if all positions are filled
        //check target sum
        if(sum == target)
        {
            display(N,code,0);
            cout<<endl;

            //if target is found then return
            checkTarget(N,code,targetCode,0,found);
        }
        return;
    }

    //starting from digit 0
    tryDigit(N,target,targetCode,code,i,sum, found, 0, used);

}



int main()
{
    int N,targetSum;
    
    cout<<"Enter Number of Positions (0-9): ";
    cin>> N;

    cout<<"Enter a target sum: ";
    cin>>targetSum;

    int targetCode[N],code[N];

    cout<<"Enter Target Code: ";
    readTarget(N,targetCode,0);

    bool used[10] = {false};
    bool found = false;
    codeGenerator(N,targetSum,targetCode,code,0,0,found,used);

    if(found){
        cout<<"Code Found!\n";
    }
    else{
        cout<<"Code Not Found! \n";
    }
}