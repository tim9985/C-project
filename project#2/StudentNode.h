#pragma once
#include "string"

using namespace std;


class StudentNode
{

public:
    StudentNode(int , string& , string&, StudentNode* target);
    ~StudentNode();

    int getStuID() const;
    string getName() const;
    string getTeamID() const;

    StudentNode* getNextStu() const;
    void setNextStu(StudentNode* next);

    StudentNode* getNextPeer() const;
    void setNextPeer(StudentNode* next);



private:
    int stuID;
    string name;
    string teamID;
    StudentNode* nextStu;
    StudentNode* nextPeer;
};