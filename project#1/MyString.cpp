#include "MyString.h"
#include <iostream>

using namespace std;

MyString::MyString() {
    size = 0;
    capacity = 8;
    str = new char[capacity];
    str[0] = '\0';
}

MyString::MyString(const MyString &srcStr) {
    size = srcStr.size;
    capacity = srcStr.capacity;
    str = new char[capacity];
    cstrCopy(str, srcStr.str);
}

MyString::MyString(const char *cstr2nd) {
    size = length(cstr2nd);
    capacity = (size / 8) * 8 + 8;
    str = new char[capacity];
    cstrCopy(str, cstr2nd);
}

MyString::~MyString() {
    delete[] str;
}

int MyString::length() const {
    return size;
}

bool MyString::isEmpty() const {
    return size == 0;
}

int MyString::getCapacity() const {
    return capacity;
}

void MyString::clear() {
    size = 0;
    str[0] = '\0';
}

char& MyString::at(int pos) {
    return str[pos];
}

char& MyString::operator[](int pos) {
    return str[pos];
}

const char& MyString::operator[](int pos) const {
    return str[pos];
}

MyString& MyString::operator=(const MyString &srcStr) {
    if (this == &srcStr) {
        return *this;
    }
    delete[] str;

    size = srcStr.size;
    capacity = srcStr.capacity;
    str = new char[capacity];
    cstrCopy(str, srcStr.str);

    return *this;
}

MyString& MyString::operator=(const char *cstr2nd) {
    size = length(cstr2nd);
    if (capacity <= size) {
        delete[] str;
        capacity = (size / 8) * 8 + 8;
        str = new char[capacity];
    }
    cstrCopy(str, cstr2nd);
    return *this;
}

const MyString MyString::operator+(const char *cstr2nd) const {
    MyString tmp;
    tmp.size = this->size + length(cstr2nd);

    if (tmp.capacity <= tmp.size) {
        delete[] tmp.str;
        tmp.capacity = (tmp.size / 8) * 8 + 8;
        tmp.str = new char[tmp.capacity];
    }

    cstrCopy(tmp.str, this->str);
    cstrCat(tmp.str, cstr2nd);

    return tmp;
}

const MyString MyString::operator+(const MyString& str2nd) const {
    return *this + str2nd.str;
}

bool MyString::operator==(const MyString &str) const {
    if (this->size != str.size) {
        return false;
    }
    return cstr_cmp(this->str, str.str) == 0;
}

bool MyString::operator!=(const MyString &str) const {
    return !(*this == str);
}

bool MyString::operator==(const char *cstr2nd) const {
    if (this->size != length(cstr2nd)) {
        return false;
    }
    return cstr_cmp(this->str, cstr2nd) == 0;
}

bool MyString::operator!=(const char *cstr2nd) const {
    return !(*this == cstr2nd);
}

bool MyString::operator <(const MyString &subStr) const {
    return cstr_cmp(str, subStr.str) < 0;
}
bool MyString::operator <=(const MyString &subStr) const {
    return cstr_cmp(str, subStr.str) <= 0;
}
bool MyString::operator >(const MyString &subStr) const {
    return cstr_cmp(str, subStr.str) > 0;
}
bool MyString::operator >=(const MyString &subStr) const {
    return cstr_cmp(str, subStr.str) >= 0;
}
bool MyString::operator <(const char* str2nd) const {
    return cstr_cmp(str, str2nd) < 0;
}
bool MyString::operator <=(const char* str2nd) const {
    return cstr_cmp(str, str2nd) <= 0;
}
bool MyString::operator >(const char* str2nd) const {
    return cstr_cmp(str, str2nd) > 0;
}
bool MyString::operator >=(const char* str2nd) const {
    return cstr_cmp(str, str2nd) >= 0;
}

int MyString::find(const char *cSubStr, int pos) const {
    int subStrLength = length(cSubStr);
    if (subStrLength == 0) return pos;

    if (pos < 0) pos = 0;
    if (pos >= this->size) pos = this->size - 1;
    if (pos < 0) pos = 0;

    for (int i = pos; i <= this->size - subStrLength; i++) {
        bool found = true;
        for (int j = 0; j < subStrLength; j++) {
            if (this->str[i + j] != cSubStr[j]) {
                found = false;
                break;
            }
        }
        if (found) return i;
    }
    return -1;
}

int MyString::find(const MyString &subStr, int pos) const {
    return find(subStr.str, pos);
}

MyString& MyString::operator+=(const char* str2nd) {
    int str2ndLen = length(str2nd);
    if (str2ndLen == 0) return *this;

    int newSize = this->size + str2ndLen;

    if (newSize >= this->capacity) {
        int newCap = this->capacity;
        while (newCap <= newSize) {
            newCap *= 2;
        }
        
        char* tmp = new char[newCap];
        cstrCopy(tmp, this->str);
        
        delete[] this->str;
        this->str = tmp;
        this->capacity = newCap;
    }

    cstrCat(this->str, str2nd);
    
    this->size = newSize;
    return *this;
}

MyString& MyString::operator+=(const MyString &subStr) {
    return *this += subStr.str;
}

MyString& MyString::append(const char* str2nd) {
    return *this += str2nd;
}

MyString& MyString::append(const MyString &subStr) {
    return *this += subStr.str;
}

void MyString::push_back(char c) {
    if (this->size + 1 >= this->capacity) {
        resize();
    }
    str[this->size] = c;
    this->size++;
    str[this->size] = '\0';
}

void MyString::resize() {
    capacity = capacity * 2;
    char* tmp = new char[capacity];
    cstrCopy(tmp, str);
    delete[] str;
    str = tmp;
}

void MyString::resize(int newSize) {
    delete[] str;
    capacity = (newSize / 8) * 8 + 8;
    str = new char[capacity];
    size = 0;
    str[0] = '\0';
}

void MyString::cstrCopy(char* to, const char* from) {
    int index = 0;
    while (from[index] != '\0') {
        to[index] = from[index];
        index++;
    }
    to[index] = '\0';
}

void MyString::cstrCat(char* to, const char* from) {
    int start = length(to);
    int index = 0;
    while (from[index] != '\0') {
        to[start + index] = from[index];
        index++;
    }
    to[start + index] = '\0';
}

int MyString::length(const char* target) {
    int index = 0;
    while (target[index] != '\0') {
        index++;
    }
    return index;
}

int MyString::cstr_cmp(const char* s1, const char* s2) {
    int i = 0;
    while (s1[i] != '\0' && s2[i] != '\0') {
        if (s1[i] != s2[i]) {
            return s1[i] - s2[i];
        }
        i++;
    }
    return s1[i] - s2[i];
}

istream& operator>>(istream& is, MyString& str) {
    str.clear();
    char ch;

    while (is.get(ch)) {
        if (ch != ' ' && ch != '\n' && ch != '\t') {
            break;
        }
    }

    if (is.good() && (ch != ' ' && ch != '\n' && ch != '\t')) {
        str.push_back(ch);

        while (is.get(ch)) {
            if (ch == ' ' || ch == '\n' || ch == '\t') {
                is.putback(ch);
                break;
            }
            str.push_back(ch);
        }
    }
    return is;
}

istream& getline(istream& is, MyString &str, char delim) {
    str.clear();
    char c;
    
    while (is.get(c) && c != delim) {
        str.push_back(c);
    }
    
    return is;
}

ostream& operator<<(ostream& os, const MyString &str) {
    for (int i = 0; i < str.length(); i++) {
        os << str[i];
    }
    return os;
}

