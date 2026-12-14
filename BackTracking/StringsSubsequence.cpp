#include <iostream>
#include <string>
using namespace std;

void generateString(string str,int index, string current){
    if(index == str.length()){
        cout<<current<<endl;
        return;
    }

    generateString(str,index+1,current + str[index]); //include
    generateString(str,index+1,current); //exclude
}

int main() {
    string str = "abc";

    generateString(str, 0, "");

    return 0;
}