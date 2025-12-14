#include <iostream>
using namespace std;

int main() {
  int num;
  cin >> num;

  while (num) {
    int input;
    cin >> input;

    for (int i = 0; i < input; i++) {
      for (int j = 0; j < input - i - 1; j++) {
        cout << " ";
      }

      for (int j = 0; j < input + (2 * i); j++) {
        cout << "*";
      }

      cout << endl;
    }

    for (int i = 0; i < input - 1; i++) {
      for (int j = 0; j < input + 2 * (input - 1); j++) {
        cout << "*";
      }
      cout << endl;
    }

    for (int i = 0; i < input - 1; i++) {
      for (int j = 0; j < i + 1; j++) {
        cout << " ";
      }
      for (int j = 0; j < input + 2 * (input - 1) - 2 * (i + 1); j++) {
        cout << "*";
      }
      cout << endl;
    }

    num--;
  }
}