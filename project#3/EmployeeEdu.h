#pragma once
#include "AdStudent.h"

class EmployeeEdu : public AdStudent
{
private:
    string company;
    string position;
    static int nextId; // 정적 변수

public:
    EmployeeEdu(string n, string com, string pos, string c, string tel);
    // 파일 로딩용 생성자
    EmployeeEdu(string id, string n, string com, string pos, string c, string tel);

    void print() const override; // 안전장치; 부모 가상함수 재정의
    void save(ofstream &fout) const override;
    bool modify(MyList<AdStudent> &students) override;
};