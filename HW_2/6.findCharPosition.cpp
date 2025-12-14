#include <iostream>
#include <string.h>
using namespace std;

int main() {
  string inStr;
  cin >> inStr;

  int alphabet[26];
  for (int i = 0; i < 26; i++) {
    alphabet[i] = -1;
  }

  int index = 0;
  while (1) {
    if (inStr[index] == '\0') {  // 모르겠어서 인터넷 참고하였습니다.
      break;
    }

    int tmp = inStr[index] - 'a';
    if (tmp < 26 && tmp >= 0) {
      if (alphabet[tmp] == -1) {
        alphabet[tmp] = index;
      }
    }

    index++;
  }

  for (int i = 0; i < 26; i++) {
    cout << alphabet[i] << " ";
  }
}