#include <iostream>
using namespace std;

void printMultiplication(int, int, int);

void printMultiplication(int n, int m, int digits){
    int sum = 0;

    for(int i = 0, decimal = 1; i < digits; i++, decimal *= 10){
        int digit = m % 10;
        int result = n * digit;
        cout << result << endl;
        sum += result * decimal;

        m /= 10;
    }

    cout << sum;
}


int main(){

    const int DIGITS = 3;
    int input1, input2;

    cin >> input1 >> input2;

    printMultiplication(input1, input2, DIGITS);

}