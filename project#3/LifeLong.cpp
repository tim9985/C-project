#include "LifeLong.h"
#include "MyList.h"
#include <sstream>

LifeLong::LifeLong(string id, string n, string c, int t, string tel)
    : AdStudent(n, c, tel), tuition(t) {
    this->id = id;
}

void LifeLong::print() const {
    cout << "[LifeLong] " << name << " (" << id << ") " << course << " " 
         << tuition << " " << phone << endl;
}

void LifeLong::save(ofstream& fout) const {
    fout << "LifeLong " << id << " " << name << " " << course << " " 
         << tuition << " " << phone << endl;
}

bool LifeLong::modify(MyList<AdStudent>& students) {
    cout << "Input Modified Info with Course Amount Tel" << endl;
    string line;
    getline(cin >> ws, line);
    istringstream iss(line);

    string newCourse, newPhone;
    int newTuition = 0;
    if (!(iss >> newCourse >> newTuition >> newPhone)) {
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
    tuition = newTuition;
    phone = newPhone;
    
    return true;
}