#include "ShortTermEdu.h"
#include <iomanip>
#include <sstream>
#include <iostream>
#include <fstream>
#include "MyList.h"

using namespace std;

int ShortTermEdu::nextId = 1;

ShortTermEdu::ShortTermEdu(string n, string c, string d, string tel)
    : AdStudent(n, c, tel), dept(d) {
    stringstream ss;
    ss << "S" << setfill('0') << setw(5) << nextId++;
    this->id = ss.str();
}

ShortTermEdu::ShortTermEdu(string existId, string n, string c, string d, string tel)
    : AdStudent(n, c, tel), dept(d) {
    this->id = existId;
}

string ShortTermEdu::getDept() const { 
    return dept; 
}

void ShortTermEdu::print() const {
    cout << "[ShortTermEdu] " << name << " (" << id << ") " << course << " " 
         << dept << " " << phone << endl;
}

void ShortTermEdu::save(ofstream& fout) const {
    fout << "ShortTermEdu " << id << " " << name << " " << course << " " 
         << dept << " " << phone << endl;
}

bool ShortTermEdu::modify(MyList<AdStudent>& students) {
    cout << "Input Modified Info with Course Dept Tel" << endl;
    string line;
    getline(cin >> ws, line);
    istringstream iss(line);

    string newCourse, newDept, newPhone;
    if (!(iss >> newCourse >> newDept >> newPhone)) {
        cout << "<ERROR> Invalid input format." << endl;
        return false;
    }

    if (newPhone != phone) {
        AdStudent* conflict = students.findByPhone(newPhone);
        if (conflict != nullptr && conflict != this) {
            cout << "<ERROR> The same Phone Number already exists." << endl;
            return false;
        }
    }

    course = newCourse;
    dept = newDept;
    phone = newPhone;
    return true;
}