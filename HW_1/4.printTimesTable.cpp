#include <iostream>
#include <iomanip>
using namespace std;

int main() {
  int num;
  cin >> num;

  while (num) {
    int max;
    int count;
    int col;
    int row;
    int isInt;

    cin >> max >> count >> col;

    if (max % col) {
      row = max / col + 1;
      isInt = 0;
    } else {
      row = max / col;
      isInt = 1;
    }

    for (int i = 0; i < row; i++) {
      // 딱 떨어지지 않을 경우 break 대체제
      int target = col;
      if (i == row - 1 && isInt == 0) {
        target -= 1;
      }

      for (int j = 0; j < count; j++) {
        for (int k = 0; k < target; k++) {
          cout << (k + (i * col) + 1) << setw(2) << "*" << setw(3) << (j + 1) << " ="
              << setw(5) << (k + (i * col) + 1) * (j + 1) << "     ";
        }
        cout << endl;
      }
      cout << endl << endl;
    }

    num--;
  }
}