#include <iostream>
using namespace std;

int itertation(int n){

    int sum = 1;

    for(int i = n; i ; i --){
        sum *= i;
    }

    return sum;

}

int recursive(int n){
    if (n < 1) return 0 ;
    else if (n < 2) return 1 ;
    else return n * recursive(n-1) ;     //  교수님이 도와주심 N! = N * (N-1) 
}

int main(){
    
    int cnt; 
    int input;
    cin >> cnt;

    while (cnt)
    {
        cin >> input;

        cout << "iteration = " << itertation(input) << endl;
        cout << "recursive = " << recursive(input) << endl;
        cout << endl;

        cnt--;
    }
    
}

// int배열에 각 자리수의 숫자 하나씩 저장하면 무한 정수를 저장매체가 허용하는 범위까지 저장할수 있을거 같습니다.