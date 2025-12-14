#include "EmployeeEdu.h"
#include "MyList.h"
#include <iomanip>
#include <sstream>

int EmployeeEdu::nextId = 1;

EmployeeEdu::EmployeeEdu(string n, string com, string pos, string c, string tel)
    : AdStudent(n, c, tel), company(com), position(pos) {
    stringstream ss;
    ss << "E" << setfill('0') << setw(5) << nextId++;
    this->id = ss.str();
}

EmployeeEdu::EmployeeEdu(string existId, string n, string com, string pos, string c, string tel)
    : AdStudent(n, c, tel), company(com), position(pos) {
    this->id = existId;
}

void EmployeeEdu::print() const {
    cout << "[EmployeeEdu] " << name << " (" << id << ") " << company << " " 
         << position << " " << course << " " << phone << endl;
}

void EmployeeEdu::save(ofstream& fout) const {
    fout << "EmployeeEdu " << id << " " << name << " " << company << " " 
         << position << " " << course << " " << phone << endl;
}

bool EmployeeEdu::modify(MyList<AdStudent>& students) {
    cout << "Input Modified Info with Company Position Course Tel" << endl;
    string line;
    getline(cin >> ws, line);
    istringstream iss(line);

    string newCompany, newPosition, newCourse, newPhone;
    if (!(iss >> newCompany >> newPosition >> newCourse >> newPhone)) {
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

    company = newCompany;
    position = newPosition;
    course = newCourse;
    phone = newPhone;
    
    return true;
}