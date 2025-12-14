#include "AdStudent.h"

AdStudent::AdStudent(string n, string c, string p) : name(n), course(c), phone(p) {}

AdStudent::~AdStudent() {}
//상속에서 deleter 파괴자를 구현하는것

string AdStudent::getId() const { 
    return id; 
}

string AdStudent::getPhone() const { 
    return phone; 
}

string AdStudent::getName() const { 
    return name; 
}

string AdStudent::getCourse() const { 
    return course; 
}

void AdStudent::setCourse(string c) { 
    course = c; 
}

bool AdStudent::operator<(const AdStudent &other) const
{
    if (this->name != other.name)
    {
        return this->name < other.name;
    }
    return this->phone < other.phone;
}

bool AdStudent::operator==(const string &key) const
{
    return (this->id == key || this->phone == key);
}