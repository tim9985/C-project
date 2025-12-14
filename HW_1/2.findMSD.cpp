#include <iostream>
using namespace std;


int main(){
    
    int num;
    int input;

    cin >> num;

    while (num){
        int digit;
        int cnt = 0;

        cin >> input;

        while (input)
        {
            digit = input % 10;
            input /= 10;
            cnt++;
        }
        
        cout << "[" << cnt << "]" << " = " << digit << endl ;
        num--;
    }
    
}
