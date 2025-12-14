#include <iostream>
#include <iomanip>
using namespace std;

const int SIZE = 3;  // 전역변수는 사용하지 않아야 하나, 이번 과제에서만 사용

void transpose(int[][SIZE], int[][SIZE], int);
void add(int[][SIZE], int[][SIZE], int[][SIZE], int);
void multiply(int[][SIZE], int[][SIZE], int[][SIZE], int);
void printMatrix(int[][SIZE], int);

void transpose(int matrix[][SIZE], int transMatrix[][SIZE], int size){

    for(int i = 0; i < size ; i ++){
        for(int j = 0; j < size; j++){
            if(i != j){
                transMatrix[i][j] = matrix[j][i];
            }else{
                transMatrix[i][j] = matrix[i][j];
            }
        }
    }
}

void add(int matrix1[][SIZE], int matrix2[][SIZE], int sumMatrix[][SIZE], int size){
    for(int i = 0; i < size ; i ++){
        for(int j = 0; j < size; j++){
            sumMatrix[i][j] = matrix1[i][j] + matrix2[i][j];
        }
    }
}

void multiply(int matrix1[][SIZE], int matrix2[][SIZE], int multiMatrix[][SIZE], int size){
    for(int i = 0; i < size ; i ++){
        for(int j = 0; j < size; j++){
            int result = 0;
            for(int k = 0; k < size; k++){
                result += matrix1[i][k] * matrix2[k][j];
            }
            multiMatrix[i][j] = result; 
        }
    }
}

void printMatrix(int matrix[][SIZE], int size){
    for(int i = 0; i < size; i++){
        cout << "|";
        for(int j = 0; j < size; j++){
            cout << setw(3) << matrix[i][j];
        }
        cout << "|" << endl;
    }
}


// int main() {
//   int matrix1[SIZE][SIZE] = {{1, 2, 3}, {4, 5, 6}, {7, 8, 9}},
//       matrix2[SIZE][SIZE] = {{1, -1, 0}, {0, -1, 1}, {-1, 1, 0}};

//   int transMatrix[SIZE][SIZE], sumMatrix[SIZE][SIZE], multiMatrix[SIZE][SIZE];

//   transpose(matrix1, transMatrix, SIZE);
//   cout << "Transpose\n";
//   printMatrix(transMatrix, SIZE);

//   add(matrix1, matrix2, sumMatrix, SIZE);
//   cout << "Sum\n";
//   printMatrix(sumMatrix, SIZE);

//   multiply(matrix1, matrix2, multiMatrix, SIZE);
//   cout << "Mutiplication\n";
//   printMatrix(multiMatrix, SIZE);

//   return 0;
// }