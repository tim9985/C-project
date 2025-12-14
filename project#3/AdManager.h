#pragma once
#include "MyList.h"
#include "AdStudent.h"
#include "Gifted.h"
#include "LifeLong.h"
#include "EmployeeEdu.h"
#include "ShortTermEdu.h"
#include <iostream>
#include <string>

using namespace std;

class AdManager {
    
private:
    MyList<AdStudent> list;
    string filename;

    bool isExist(string key);

public:
    AdManager();
    ~AdManager();

    void run(const char* file);
    
    void loadFromFile();
    void saveToFile();

    void viewAll();
    void insertNew();
    void search();
    void modify();
    void deleteStudent();
};
// <stu*> => <stu> 캡슐레이션 잘하겠다 추상화의 다양 관점 , 자바와 다름 
// 