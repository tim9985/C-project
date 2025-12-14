#pragma once

using namespace std;

class Matrix{

    public:

        Matrix();
        int getSize() const;
        int getValue(int i, int j) const;

        Matrix operator !() const;
        Matrix operator +(const Matrix &other) const;
        Matrix operator *(const Matrix &other) const;

        void setValue(int i, int j, int value);
    
       
    private:

        static const int SIZE = 3;
        int arr[SIZE][SIZE];

};

ostream& operator <<(ostream& outputStream, const Matrix& matrix);
istream& operator >>(istream& inputStream, Matrix& matrix);

