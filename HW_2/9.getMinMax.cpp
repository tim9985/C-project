#include <iostream>
using namespace std;

bool readArray(int[], int);
bool getMinMax(int[], int[], int, int&, int&);

bool readArray(int arr[], int size, int type) {
  for (int i = 0; i < size; i++) {
    cin >> arr[i];
  }

  if (type == 1) {
    for (int i = 0; i < size - 1; i++) {
      if (arr[i] > arr[i + 1]) {
        cout << "[Error] Unsorted input" << endl;
        return 0;
      }
    }
  } else if (type == 2) {
    for (int i = 0; i < size - 1; i++) {
      if (arr[i] < arr[i + 1]) {
        cout << "[Error] Unsorted input" << endl;
        return 0;
      }
    }
  }

  return 1;
}

bool getMinMax(int arr1[], int arr2[], int size, int& min, int& max) {
  min = arr1[0] <= arr2[size - 1] ? arr1[0] : arr2[size - 1];
  max = arr2[0] >= arr1[size - 1] ? arr2[0] : arr1[size - 1];

  if (min == max) {
    return 0;
  }

  return 1;
}
