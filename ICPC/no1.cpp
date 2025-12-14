#include <iostream>
#include <string>

using namespace std;

int main(){
    string input;
    string result; 
    int preNum = 0;

    cin >> input;

    if(input.size() % 2 == 1){
        cout << -1;
        return 0;
    }

    int j = 0;

    for(int i = 0; i < input.size(); i += 2){
        int count = input[i] -'0';
        char val = input[i + 1];
    

        if(val == preNum){
            cout << -1;
            return 0;
        }
        result.append(count, val);

        preNum = val;

    }

    cout << result;

    return 0;

}

//1.e + 1000


