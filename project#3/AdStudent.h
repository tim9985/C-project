#pragma once
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

template <typename T>
class MyList;

class AdStudent {
protected:
    string id;
    string name;
    string course;
    string phone;

public:
    AdStudent(string n, string c, string p);
    virtual ~AdStudent(); 

    string getId() const;
    string getName() const;
    string getPhone() const;
    string getCourse() const;
    
    void setCourse(string c);

    virtual void print() const = 0; // =0은 필수 구현 대상이란 뜻
    virtual void save(ofstream& fout) const = 0;
    virtual bool modify(MyList<AdStudent>& students) = 0;

    bool operator<(const AdStudent& other) const;
    bool operator==(const string& key) const;
};