#include <iostream>
#include "MyArray.h"

using namespace std;

bool MyArray1::readAscSorted(){
    for(int i = 0; i < MyArray1::SIZE; i++){
        cin >> MyArray1::arr[i];
    }

    for(int i = 0; i < MyArray1::SIZE - 1; i++){
        if(arr[i] > MyArray1::arr[i + 1]) {
            cout << "[Error] Unsorted input" << endl;
            return 0;
        }
    }
    return 1;
}

MyArray2 MyArray1::merge(MyArray1 other){
// gpt 참고하였습니다
// MyArray2라는 객체를 반환하는 MyArray1객체의 함수

    MyArray2 resultArr;

    int i = 0, j = 0, k= 0;

  while (1)
  {
    if(MyArray1::arr[i] < other.arr[j]){
      resultArr.arr[k++] = MyArray1::arr[i++];
    }else{
      resultArr.arr[k++] = other.arr[j++];
    }

    if(i == MyArray1::SIZE || j == MyArray1::SIZE)break;
  }

  for( ; i < MyArray1::SIZE ; i){
    resultArr.arr[k++] = MyArray1::arr[i++];
  }
  for( ; j < MyArray1::SIZE ; j){
    resultArr.arr[k++] = other.arr[j++];
  }
  return resultArr;
}

void MyArray2::print(){
    for(int i = 0; i < MyArray2::SIZE; i++){
        cout << MyArray2::arr[i] << " ";
    }
    cout << endl;
}