#include <iostream>

using namespace std;


void myCopy(int* arr1, int* arr2, const int size){
    for(int i = 0; i < size; i++){
        arr1[i] = arr2[i];
    }
}

void print1DArr(int* arr, const int max){
    for(int* p = arr; p < &arr[max]; p++){
        cout << *p << " ";
    }
}


int main()
{
    const int MAX = 5;
    int arr1[MAX] = {1, 2, 3, 4, 5};
    int arr2[MAX], *p;

    // arr2 = arr1; => 단순히 arr1의 주소를 arr2에 저장하는것 뿐 아무런 동작도 하지 않습니다.
    myCopy(arr2, arr1, MAX); 
    
    // p = arr1; => arr1의 주소를 포인터 p가 가리키도록 하여 
    // 만약 arr1 배열의 원소의 값이 변하면 같이 변하므로 얕은 복사이므로 
    // 힙에 동적 메모리 할당 후 arr1을 복사해주었습니다.
    p = new int[MAX];
    myCopy(p, arr1, MAX);
    
    p[0] = 99;             
    print1DArr(arr1, MAX); 
    print1DArr(arr2, MAX);
    print1DArr(p, MAX);
    return 0;
}

