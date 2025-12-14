#pragma once
#include "AdStudent.h"

class LifeLong : public AdStudent {
private:
    int tuition; // ???

public:
    LifeLong(string id, string n, string c, int t, string tel);
    
    void print() const override;
    void save(ofstream& fout) const override;
    bool modify(MyList<AdStudent>& students) override;
};