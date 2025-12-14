#include <iostream>
using namespace std;

int main(){

    int n;
    float input;
    int digit;
    float floatNum;


    cin >> n;

    while (n){
        cin >> input;
        digit = (int)input;
        floatNum = input - digit;

        cout << digit << " + " << floatNum << endl;
        n--;
    }
}