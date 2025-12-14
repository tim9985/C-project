#include <iostream>
#include "MySet.h"

using namespace std;

MySet::MySet(){
    capacity = 4;
    size = 0;
    p = new int[capacity];
}

MySet::~MySet(){
    delete[] p;
}

int MySet::getElementByIndex(int index) const {
    return p[index];
}

int MySet::getSize()const{
    return size;
}

void MySet::add(int num){
    if(size >= capacity){
        resize();
    }
    p[size++] = num;
}

bool MySet::contains(int num) const {
    for(int i = 0; i < size; i++){
        if(p[i] == num){
            return true;
        }
    }
    return false;
}

void MySet::resize(){
    capacity *= 2;
    int* tmp = new int[capacity];
    for(int i = 0; i < size; i ++){
        tmp[i] = p[i];
    }

    delete[] p;
    p = tmp;
}

MySet& MySet::operator =(const MySet& other) {
    if (this == &other){
        return *this;
    }

    delete[] p;

    size = other.size;
    capacity = other.capacity;
    p = new int[capacity];
    for(int i = 0; i < size; i++){
        p[i] = other.p[i];
    }

    return *this;
}
MySet MySet::operator+(const MySet& other) const{
    MySet result;
    for(int i = 0; i < size; i++){
        if(!result.contains(p[i])){
            result.add(p[i]);
        }
    }
    for(int i = 0; i < other.size; i ++){
        if(!result.contains(other.p[i])){
            result.add(other.p[i]);
        }
    }
    return result;
}
MySet MySet::operator&(const MySet& other) const{
    MySet result;
    for(int i = 0; i < size; i++){
        if(other.contains(p[i])){
            result.add(p[i]);
        }
    }
    return result;
}
MySet MySet::operator-(const MySet& other) const{
    MySet result;
    for(int i = 0; i < size; i++){
        if(!other.contains(p[i])){
            result.add(p[i]);
        }
    }
    return result;
}


istream& operator >>(istream& inputStream, MySet& myset){
    int input;
    while (inputStream >> input && input != -1)
    {
        if(!myset.contains(input)){ 
            myset.add(input);
        }
    }
    return inputStream;
}

ostream& operator <<(ostream& outputStream, const MySet& myset){
    

    int n = myset.getSize();
    int* temp = new int[n];

    for (int i = 0; i < n; ++i){
        temp[i] = myset.getElementByIndex(i);
    }
    
    for (int i = 1; i < n; i++) {
        int key = temp[i];
        int j = i - 1;
        while (j >= 0 && temp[j] > key) {
            temp[j + 1] = temp[j];
            j = j - 1;
        }
        temp[j + 1] = key;
    }

    outputStream << "{ ";
    for (int i = 0; i < n; ++i){
        outputStream << temp[i];
        if (i < n - 1){
            outputStream << ", ";
        }
    }
    outputStream << " }";
    
    delete[] temp;
    
    return outputStream;
}