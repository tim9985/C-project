#pragma once
#include <iostream>

using namespace std;

class MySet
{

public:
    MySet();
    ~MySet();
    int getElementByIndex(int index) const;
    int getSize() const;
    void add(int num);
    bool contains(int num) const;
    void resize();

    MySet& operator =(const MySet& other);
    MySet operator +(const MySet& other) const;
    MySet operator &(const MySet& other) const;
    MySet operator -(const MySet& other) const;

private:
    int capacity;
    int size;
    int *p;
};
istream& operator >>(istream& inputStream, MySet& myset);
ostream& operator <<(ostream& outputStream, const MySet& myset);