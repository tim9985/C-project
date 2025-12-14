#include <iostream>
#include "Fraction.h"

using namespace std;

Fraction::Fraction(){
    child = 1;
    parent = 1;
}

Fraction::Fraction(int c, int p){
    set(c, p);
}

int Fraction::getChild() const{
    return child;
}

int Fraction::getParent() const{
    return parent;
}

void Fraction::set(int c, int p){
    // 분모 양수화
    if(p < 0){
        c *= -1;
        p *= -1;
    }
    parent = p; 
    child = c;

    //약분 시행
    Fraction::reduce();
}

void Fraction::reduce() {

    if(parent == 0){
        cout << "Err" << endl;
        parent = 1;
        return;
    }else{
        // 약수 찾기위해 양의 실수로 바꿔주기
        int mark = 1;
        if(child < 0) {
            mark = -1; 
            child *= -1;
        }

        // 최대공약수 찾기
        int divisor;
        for(int cnt = 1; cnt <= child && cnt <= parent; cnt++ ){
            if(child % cnt == 0 && parent % cnt == 0){
                divisor = cnt;
            }
        }

        // 음수였다면 마이너스 붙여주기
        child = (child / divisor) * (mark);
        parent = parent / divisor;
        mark = mark;
    }
}

Fraction Fraction::operator +(const Fraction& other) const{
    Fraction result;

    // 통분 및 덧셈 
    result.parent = parent * other.parent;
    result.child = (child * other.parent) + (other.child * parent);

    // 약분
    result.reduce();

    return result;
}

ostream& operator <<(ostream& outputStream,const Fraction& fraction) {
    if(fraction.getParent() == 1){
        outputStream << fraction.getChild();
    }else{
        outputStream << fraction.getChild() << "/" << fraction.getParent();
    }
    return outputStream;
}
