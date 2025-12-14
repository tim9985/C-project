#include <iostream>
#include <iomanip>
#include "Day.h"
#include "DDay.h"

Day::Day(){
    year = 0; 
    month = 0;
    day = 0;
}

Day::Day(int year, int month, int day):year(year),month(month), day(day){}

int Day::getDay() const{
    return day;
}

int Day::getMonth() const{
    return month; 
}

int Day::getYear() const{
    return year;
}

ostream& operator <<(ostream& outputStream, const Day& day){
    outputStream << setw(4) << setfill('0') << day.getYear() << "/"
                  << setw(2) << setfill('0') << day.getMonth() << "/"
                  << setw(2) << setfill('0') << day.getDay();
    return outputStream;
}



bool Day::isLeap(int year) const{
    return ((year % 4 == 0) && (year % 100 != 0) ) || (year % 400 ==0);
}

int Day::getDaysOfMonth(int year, int month) const{
    if( month == 2){
        if(isLeap(year)){
            return 29;
        }else{
            return 28;
        }
    }else if(month == 4 || month == 6 || month == 9 || month == 11){
        return 30;
    }else if(month == 1 || month == 3 || month == 5 || month == 7 || month == 8 || month == 10 || month == 12){
        return 31;
    }else{
        return -1;
    }
}


Day Day::operator++() {
    Day temp(year, month, day);
    temp.day++;
    if (temp.day > temp.getDaysOfMonth(temp.year, temp.month)) {
        temp.day = 1;
        temp.month++;
        if (temp.month > 12) {
            temp.month = 1;
            temp.year++;
        }
    }
    return temp;  
}

Day Day::operator--(){
    Day temp(year, month, day);
    temp.day--;
    if (temp.day <= 0) {
        temp.month--;
        if (temp.month <= 0) {
            temp.year--;
            temp.month = 12;
        }
        temp.day = getDaysOfMonth(temp.year, temp.month);
    }
    return temp;  
}

Day Day::operator+(int amount){
    Day temp(year, month, day);
    temp.day += amount;
    int tmpDay ;

    tmpDay = temp.getDaysOfMonth(temp.year, temp.month)
    while (temp.day > tmpDay)
    {
        temp.day -= tmpDay;
        temp.month++;
        if(temp.month > 12){
            temp.year++;
            temp.month = 1;
        }
        tmpDay = temp.getDaysOfMonth(temp.year, temp.month)
    }

    return temp;
}

Day Day::operator-(int amount){
    Day temp(year, month, day);
    temp.day -= amount;

    while (temp.day <= 0)
    {
        temp.month--;
        if(temp.month <= 0){
            temp.year--;
            temp.month = 12;
        }
        temp.day += temp.getDaysOfMonth(temp.year, temp.month);
    }

    return temp;
}