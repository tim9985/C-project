#include <iostream>
#include "Day.h"
#include "DDay.h"

using namespace std;

DDay::DDay(){
    today = Day(2025, 10, 02);
    dDay = Day(2025, 10, 02);
    gap = 0;
}

DDay::DDay(Day day){
    today = day;
    dDay = day;
    gap = 0;
}


void DDay::run(){
    char input[9];

    bool isRunning = 1;
    print();
    while (isRunning)
    {
        cout << endl << ">> Move date(yyyymmdd, Tomorrow(T/t), Yesterday(Y/y)), Set D-day(+/-int), or Quit(Q/q) : " ;
        cin.getline(input, 9);

        if( '0' <= input[0]  && input[0] <= '9'){
            int y = 0, m = 0, d = 0;

            for(int i = 0; i < 4; i++){
                y = y * 10 + (input[i] - '0'); 
            }

            for(int i = 4; i < 6; i++){
                m = m * 10 + (input[i] - '0'); 
            }

            for(int i = 6; i < 8; i++){
                d = d * 10 + (input[i] - '0'); 
            }

            if(d > today.getDaysOfMonth(y, m)){
                cout << "ERROR" << endl;
                continue;
            }
            today = Day(y, m, d);
            dDay = today + gap;
            
        }else if(input[0] == 't' || input[0] == 'T'){
            today = ++today;
            dDay = ++dDay;
        }else if(input[0] == 'y' || input[0] == 'Y'){
            today = --today;
            dDay = --dDay;
        }else if(input[0] == '+'){
            int amount = 0;
            for(int i = 1; input[i] != '\0'; i++){
                amount = amount * 10 + (input[i] - '0');
            }
            dDay = today + amount;
            gap = amount;
        }else if(input[0] == '-'){
            int amount = 0;
            for(int i = 1; input[i] != '\0'; i++){
                amount = amount * 10 + (input[i] - '0');
            }
            dDay = today - amount;
            gap = -amount;
        }else if(input[0] == 'q' || input[0] == 'Q'){
            isRunning = 0;
        }else{
            cout << "ERROR" << endl;
        }
        print();
    }
}

void DDay::print(){
    cout << today << " [D-day:" << ((gap >= 0) ? "+" : "-") << ((gap >= 0) ? gap : -gap) << "] " << dDay << endl;
}
