#pragma once
#include "AdStudent.h"

class Gifted : public AdStudent {
private:
    string middleSchool;
    string parentName;
    string parentPhone;

public:
    Gifted(string id, string n, string school, string c, string tel, string pName, string pTel);
    
    void print() const override;
    void save(ofstream& fout) const override;
    bool modify(MyList<AdStudent>& students) override;
};