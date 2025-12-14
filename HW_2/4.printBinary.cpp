#include <iostream>
#include <iomanip>
using namespace std;

int getBinaryExponents(int n) {
    int fourBitsCnt = 0;

    while (n) {
      n /= 15;
      fourBitsCnt++;
    }

    return fourBitsCnt;
  }

int main() {
  int cnt;
  int input;

  cin >> cnt;

  while (cnt) {
    cin >> input;
    int binarydigit = getBinaryExponents(input) * 4;
    bool digits[binarydigit];

    for (int i = binarydigit - 1 ; i >= 0; i--) {
      digits[i] = input % 2;
      input /= 2;
    }

    int isOneAppear = 0;
    for (int i = 0; i < binarydigit; i++) {
        if(isOneAppear == 0 && digits[i] == 1){
            isOneAppear = 1;
        }
        
        if(isOneAppear){
            cout << digits[i];
        }

        if((i + 1) % 4 == 0) {
            cout << " ";
        }
    }

    cout << endl;
    cnt--;
  }
}