#pragma once
#include <fstream>
#include "StudentNode.h" 
#include <cstdint>

using namespace std;

#ifdef DEBUG_MEMORY
void printMemoryAddress(StudentNode* node, const string& msg);
#endif

class StudentList
{

public:
    StudentList();
    ~StudentList();

    void addStudent(StudentNode* stu);
    void linkTeam(); 
    void removeStuByStuID(int stuID);
    void disconnectFromTeam(StudentNode* deletedNode); 
    void printList();
    // int find(); // 사용하지 않음

    void LoadFromFile(const string& filename);
    void SaveToFile(const string &filename);


private:
    StudentNode* head; 

    int minStuID;
    int maxStuID;
    int totalStudents;
    int totalTeams;
};