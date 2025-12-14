#include "Gifted.h"
#include "MyList.h"
#include <sstream>

Gifted::Gifted(string id, string n, string school, string c, string tel, string pName, string pTel)
    : AdStudent(n, c, tel), middleSchool(school), parentName(pName), parentPhone(pTel) {
    this->id = id;
}

void Gifted::print() const {
    cout << "[Gifted] " << name << " (" << id << ") " << middleSchool << " " 
         << course << " " << phone << " " << parentName << " (" << parentPhone << ")" << endl;
}

void Gifted::save(ofstream& fout) const {
    fout << "Gifted " << id << " " << name << " " << middleSchool << " " 
         << course << " " << phone << " " << parentName << " " << parentPhone << endl;
}

bool Gifted::modify(MyList<AdStudent>& students) {
    cout << "Input Modified Info with School Course Tel ParentName ParentTel" << endl;
    string line;
    getline(cin >> ws, line);
    istringstream iss(line);

    string newSchool, newCourse, newPhone, newParent, newParentTel;
    if (!(iss >> newSchool >> newCourse >> newPhone >> newParent >> newParentTel)) {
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

    middleSchool = newSchool;
    course = newCourse;
    phone = newPhone;
    parentName = newParent;
    parentPhone = newParentTel;
    
    return true;
}