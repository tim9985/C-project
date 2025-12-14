#pragma once
#include "AdStudent.h"

using namespace std;

class ShortTermEdu : public AdStudent
{
private:
    string dept;
    static int nextId; // 학번 자동 생성


public:
    ShortTermEdu(string n, string c, string d, string tel);
    ShortTermEdu(string id, string n, string c, string d, string tel);

    virtual void print() const override;
    virtual void save(ofstream &fout) const override;
    virtual bool modify(MyList<AdStudent>& students) override;

    string getDept() const;

};