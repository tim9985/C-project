#include <iostream>
#include "Matrix.h"
#include <iomanip>

using namespace std;

Matrix::Matrix(){
    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            arr[i][j] = 0;
        }
    }
}

void Matrix::setValue(int i, int j, int value){
    arr[i][j] = value;
}


int Matrix::getSize() const{
    return SIZE;
}

int Matrix::getValue(int i, int j) const{
    return arr[i][j];
}


istream& operator >>(istream& inputStream, Matrix& m){
    for (int i = 0; i < m.getSize(); i++)
    {
        for (int j = 0; j < m.getSize(); j++)
        {
            int num;
            inputStream >> num;
            m.setValue(i, j, num);
        }
    }
    return inputStream;
}



ostream& operator <<(ostream& outputStream, const Matrix& m){
    for (int i = 0; i < m.getSize(); i++){
        outputStream << "|";
        for (int j = 0; j < m.getSize(); j++){
            outputStream << setw(3) << m.getValue(i, j);
        }
        outputStream << " |" << endl;
    }
    return outputStream;
}

Matrix Matrix::operator !() const{
    Matrix transpose;

    for(int i = 0; i < SIZE ; i ++){
        for(int j = 0; j < SIZE; j++){
            transpose.setValue(i, j, arr[j][i]);
        }
    }
    return transpose;
}

Matrix Matrix::operator +(const Matrix &other) const{
    Matrix add;

    for(int i = 0; i < SIZE; i++){
        for(int j = 0; j < SIZE; j++){
            add.setValue(i, j, arr[i][j] + other.arr[i][j]);
        }
    }
    return add;
}

Matrix Matrix::operator *(const Matrix &other) const{
    Matrix multi;

    for(int i = 0; i < SIZE ; i ++){
        for(int j = 0; j < SIZE; j++){
            int result = 0;
            for(int k = 0; k < SIZE; k++){
                result += arr[i][k] * other.arr[k][j];
            }
            multi.setValue(i, j, result);
        }
    }
    return multi;
}

