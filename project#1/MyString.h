#pragma once
#include <iostream>
#include <istream>
#include <ostream>

class MyString
{
public:
    MyString();
    MyString(const MyString &srcStr);
    MyString(const char *cstr2nd);
    ~MyString();

    int length() const;
    bool isEmpty() const;
    int getCapacity() const;
    
    void resize();
    void clear();

    char& at(int pos);
    char& operator[](int pos);
    const char& operator[](int pos) const;

    MyString& operator =(const MyString &srcStr);
    MyString& operator =(const char *cstr2nd);

    const MyString operator +(const char *cstr2nd) const;
    const MyString operator +(const MyString& str2nd) const;

    bool operator ==(const MyString &str) const;
    bool operator !=(const MyString &str) const;
    bool operator ==(const char *cstr2nd) const;
    bool operator !=(const char *cstr2nd) const;
    bool operator <(const MyString& subStr) const;
    bool operator <=(const MyString& subStr) const;
    bool operator >(const MyString& subStr) const;
    bool operator >=(const MyString& subStr) const;
    bool operator <(const char* str2nd) const;
    bool operator <=(const char* str2nd) const;
    bool operator >(const char* str2nd) const;
    bool operator >=(const char* str2nd) const;

    int find(const char *cSubStr, int pos = 0) const;
    int find(const MyString &subStr, int pos = 0) const;

    MyString& operator += (const char *);
    MyString& operator += (const MyString &);
    MyString& append(const char *);
    MyString& append(const MyString&);

    void push_back(char c);

private:
    int size;
    int capacity;
    char* str;

    void resize(int newSize);

    static void cstrCopy(char* to, const char* from);
    static void cstrCat(char* to, const char* from);
    static int length(const char* target) ;
    static int cstr_cmp(const char* s1, const char* s2) ;
};

std::istream& operator>>(std::istream& is, MyString &str);
std::istream& getline(std::istream& is, MyString &str, char delim = '\n');
std::ostream& operator<<(std::ostream& os, const MyString &str);