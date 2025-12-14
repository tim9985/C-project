#pragma once

using namespace std;

class Money
{

public:

    Money();
    Money(int dollar, int cent);

    void setValue(int dollar, int cent);

    int getDollar() const;
    int getCent() const;

    Money operator +(const Money& other) const;
    Money operator -(const Money& other) const;

    bool operator ==(const Money& other) const;
    bool operator >=(const Money& other) const;
    bool operator <=(const Money& other) const;
    bool operator >(const Money& other) const;
    bool operator <(const Money& other) const;

    int getAmount(Money money);

private:
    int dollar;
    int cent;
};

istream& operator >>(istream& inputStream, Money& m);
ostream& operator <<(ostream& outputStream, const Money& m);