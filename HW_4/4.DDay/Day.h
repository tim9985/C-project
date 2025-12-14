#pragma once

using namespace std;

class Day
{

public:
    Day();
    Day(int year, int month, int day);

    int getYear() const;
    int getMonth() const;
    int getDay() const;

    bool isLeap(int year) const;
    int getDaysOfMonth(int year, int month) const;

    void set(int y, int m, int d);

    Day operator ++() ; // 전위 연산자
    Day operator --() ;
     
    Day operator +(int amout); 
    Day operator -(int amout); 



private:
    int year;
    int month;
    int day;
};

ostream& operator <<(ostream& outputStream, const Day& day);