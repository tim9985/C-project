#include <iostream>
#include "Money.h"

using namespace std;

Money::Money(){
    dollar = 0;
    cent = 0;
}

Money::Money(int d, int c):dollar(d), cent(c){}

void Money::setValue(int d, int c){

    int amount = (100 * d) + c;
    dollar = amount/100;
    cent = amount%100;
}

int Money::getDollar() const{
    return dollar;
}

int Money::getCent() const{
    return cent;
}

istream& operator >>(istream& inputStream, Money& m){
    int d, c;

    inputStream >> d >> c;
    m.setValue(d, c);

    return inputStream;
}

ostream& operator <<(ostream& outputStream, const Money& m){
    int mark = 1;
    if(m.getDollar() >= 0){
        outputStream << "$"  << m.getDollar() << "." << m.getCent();
    }else{
        outputStream << "-" << "$"  << m.getDollar() * -1 << "." << m.getCent() * -1;
    }
    return outputStream;
}

Money Money::operator +(const Money& other) const{
    Money sum;

    sum.setValue(dollar + other.dollar, cent + other.cent);

    return sum;
}

Money Money::operator -(const Money& other) const{
    Money minus;

    minus.setValue(dollar - other.dollar, cent - other.cent);

    return minus;
} 

bool Money::operator ==(const Money& other) const{
    int first = (dollar * 100) + cent;
    int second = (other.dollar * 100) + other.cent;
    if(first == second) return 1;
    return 0;
}

bool Money::operator <=(const Money& other) const{
    int first = (dollar * 100) + cent;
    int second = (other.dollar * 100) + other.cent;
    if(first <= second) return 1;
    return 0;
}

bool Money::operator >=(const Money& other) const{
    int first = (dollar * 100) + cent;
    int second = (other.dollar * 100) + other.cent;
    if(first >= second) return 1;
    return 0;
}

bool Money::operator <(const Money& other) const{
    int first = (dollar * 100) + cent;
    int second = (other.dollar * 100) + other.cent;
    if(first < second) return 1;
    return 0;
}

bool Money::operator >(const Money& other) const{
    int first = (dollar * 100) + cent;
    int second = (other.dollar * 100) + other.cent;
    if(first > second) return 1;
    return 0;
}

