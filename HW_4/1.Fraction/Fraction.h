#pragma once

#include <iostream>

using namespace std;

class Fraction
{

public:
    Fraction();
    Fraction(int c, int p);

    int getChild() const;
    int getParent() const;
    void set(int c, int p);
    void reduce();
    
    Fraction operator +(const Fraction &fraction) const;

private:
    int child;
    int parent;
};

ostream& operator <<(ostream& outputStream, const Fraction& fraction);