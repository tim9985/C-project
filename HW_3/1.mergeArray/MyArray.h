#pragma

class MyArray2;

class MyArray1{

    public:
        bool readAscSorted();
        MyArray2 merge(MyArray1 arr);
        static const int SIZE = 5;
        int arr[SIZE];
    private:
        
};

class MyArray2{

    public:
        
        void print();
        static const int SIZE = 10;
        int arr[SIZE];
    private:
        
};