#include <iostream>
using namespace std;

bool readAscSortedArray(int[], int);
void mergeArray(int[], int[], int[], int);
void printArray(int[], int);

bool readAscSortedArray(int arr[], int size) {
  
  for(int i = 0; i < size; i++){
    cin >> arr[i];
  }

  for (int i = 0; i < size - 1; i++) {
    if (arr[i] > arr[i + 1]) {
      cout << "[Error] Unsorted input" << endl;
      return 0;
    }
  }
  
  return 1;
}

void mergeArray(int arr1[], int arr2[], int resultArr[], int size){

  int i = 0, j = 0, k= 0;

  while (1)
  {
    if(arr1[i] < arr2[j]){
      resultArr[k++] = arr1[i++];
    }else{
      resultArr[k++] = arr2[j++];
    }

    if(i == size || j == size)break;
  }

  for( ; i < size ; i){
    resultArr[k++] = arr1[i++];
  }
  for( ; j < size ; j){
    resultArr[k++] = arr2[j++];
  }
}

void printArray(int resultArr[], int size){
  for(int i = 0; i < size; i++){
    cout << resultArr[i] << " ";
  }
  cout << endl;
}

// int main() {
//   const int SIZE = 5;
//   int cnt, arr1[SIZE], arr2[SIZE], resultArr[SIZE * 2];
//   cin >> cnt;
//   for (int i = 0; i < cnt; ++i) {
//     if (readAscSortedArray(arr1, SIZE) && readAscSortedArray(arr2, SIZE)) {
//       mergeArray(arr1, arr2, resultArr, SIZE);
//       printArray(resultArr, SIZE * 2);
//     } 
//   }
//   return 0;
// }