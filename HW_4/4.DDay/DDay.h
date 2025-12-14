#pragma once

using namespace std;

class DDay
{

public:
    
    DDay();
    DDay(Day day);
    
    void run();
    void print();

    
private:
    Day today;
    Day dDay;
    int gap;
};


