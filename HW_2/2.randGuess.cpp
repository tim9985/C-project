#include <iostream>
#include <time.h>;
using namespace std;

int main(){
    
    int input;
    int cnt = 0;
    
    cout << "I have specified one natural number less than or equal to 100." << endl;
    srand((unsigned int)time(NULL));
    // srand() 없을 경우 항상 같은 숫자 41이 랜덤 숫자로 저장되며, 시간에 따른 srand()을 사용했을 경우 난수가 랜덤하게 저장됩니다.
    int randInt = rand() % 101;
    
    while (1)
    {
        cout << "Guess the number and enter it : " ;
        cin >> input;
        cnt++;

        if(input < randInt){
            cout << "The number I specified is a number greater than " << input << endl << endl;
        }else if(input > randInt){
            cout << "The number I specified is a number less than " << input << endl << endl;
        }else{
            cout << "Got it!!! You've succeeded in the " << cnt << "-th times!";
            break;
        }
    }
    

}