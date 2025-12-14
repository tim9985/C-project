#include "AdManager.h"
#include <iostream>
#include <fstream>

using namespace std;

AdManager::AdManager() {}

AdManager::~AdManager() {}

bool AdManager::isExist(string key)
{
    return list.find(key) != nullptr;
}

void AdManager::run(const char *file)
{
    filename = file;
    loadFromFile();
    viewAll();

    int input;
    while (true)
    {

        cout << "\n[1] View all / [2] Search / [3] Insert New / [4] Modify / [5] Delete / [6] Exit: ";
        cin >> input;

        switch (input)
        {
        case 1:
            viewAll();
            break;
        case 2:
            search();
            break;
        case 3:
            insertNew();
            break;
        case 4:
            modify();
            break;
        case 5:
            deleteStudent();
            break;
        case 6:
        {
            char save;
            cout << "W/w to save changes to " << filename << ", C/c otherwise: ";
            cin >> save;
            if (save == 'W' || save == 'w')
            {
                saveToFile();
                cout << "Save changes and Exit" << endl;
            }
            else
            {
                cout << "Exit without Saving" << endl;
            }
            return;
        }
        default:
            cout << "Invalid input." << endl;
        }
    }
}

void AdManager::loadFromFile()
{
    ifstream fin(filename);

    if (!fin)
        return;

    string type;
    while (fin >> type)
    {

        AdStudent *s = nullptr;

        if (type == "Gifted")
        {
            string id, name, school, course, tel, pName, pTel;
            fin >> id >> name >> school >> course >> tel >> pName >> pTel;
            s = new Gifted(id, name, school, course, tel, pName, pTel);
        }
        else if (type == "LifeLong")
        {
            string id, name, course, tel;
            int tuition;
            fin >> id >> name >> course >> tuition >> tel;
            s = new LifeLong(id, name, course, tuition, tel);
        }
        else if (type == "EmployeeEdu")
        {
            string id, name, com, pos, course, tel;
            fin >> id >> name >> com >> pos >> course >> tel;
            s = new EmployeeEdu(id, name, com, pos, course, tel);
        }
        else if (type == "ShortTermEdu")
        {
            string id, name, course, dept, tel;
            fin >> id >> name >> course >> dept >> tel;
            s = new ShortTermEdu(id, name, course, dept, tel);
        }

        if (s != nullptr)
        {
            list.insertSorted(s);
        }
    }
    fin.close();
}

void AdManager::saveToFile()
{
    ofstream fout(filename);
    Node<AdStudent> *curr = list.getHead();

    while (curr != nullptr)
    {
        curr->data->save(fout);
        curr = curr->next;
    }

    fout.close();
}

void AdManager::viewAll()
{
    cout << "**** AdStudent List ****" << endl;
    
    Node<AdStudent> *curr = list.getHead();
    while (curr != nullptr)
    {
        curr->data->print();
        curr = curr->next;
    }
}

void AdManager::insertNew()
{
    cout << "Input Type (Gifted/LifeLong/EmployeeEdu/ShortTermEdu): ";
    string type;
    cin >> type;

    if (type == "Gifted")
    {
        cout << "Input: ID Name School Course Tel ParentName ParentTel" << endl;
        string id, name, school, course, tel, pName, pTel;
        cin >> id >> name >> school >> course >> tel >> pName >> pTel;

        if (isExist(id) || isExist(tel))
        {
            cout << "<ERROR> The same ID or Phone Number already exists." << endl;
            return;
        }

        AdStudent *s = new Gifted(id, name, school, course, tel, pName, pTel);
        list.insertSorted(s);
        cout << "<INSERT> ";
        s->print();
    }

    else if (type == "LifeLong")
    {
        cout << "Input: ID Name Course Amount Tel" << endl;
        string id, name, course, tel;
        int tuition;
        cin >> id >> name >> course >> tuition >> tel;

        if (isExist(id) || isExist(tel))
        {
            cout << "<ERROR> The same ID or Phone Number already exists." << endl;
            return;
        }
        AdStudent *s = new LifeLong(id, name, course, tuition, tel);
        list.insertSorted(s);
        cout << "<INSERT> ";
        s->print();
    }

    else if (type == "EmployeeEdu")
    {
        cout << "Input: Name Company Position Course Tel" << endl;
        string name, com, pos, course, tel;
        cin >> name >> com >> pos >> course >> tel;

        if (isExist(tel))
        {
            cout << "<ERROR> The same ID or Phone Number already exists." << endl;
            return;
        }

        AdStudent *s = new EmployeeEdu(name, com, pos, course, tel);
        list.insertSorted(s);
        cout << "<INSERT> ";
        s->print();
    }

    else if (type == "ShortTermEdu")
    {
        cout << "Input: Name Course Dept Tel" << endl;
        string name, course, dept, tel;
        cin >> name >> course >> dept >> tel;

        if (isExist(tel))
        {
            cout << "<ERROR> The same ID or Phone Number already exists." << endl;
            return;
        }

        AdStudent *s = new ShortTermEdu(name, course, dept, tel);
        list.insertSorted(s);
        cout << "<INSERT> ";
        s->print();
    }

    else
    {
        cout << "<ERROR> Invalid type." << endl;
    }
}

void AdManager::search()
{
    cout << "Input Course: ";
    string course;
    cin >> course;

    Node<AdStudent> *curr = list.getHead();
    bool found = false;
    while (curr != nullptr)
    {
        if (curr->data->getCourse() == course)
        {
            curr->data->print();
            found = true;
        }
        curr = curr->next;
    }
    if (!found)
        cout << "No students found in this course." << endl;
}

void AdManager::modify()
{
    cout << "Input ID or Phone Number: ";
    string key;
    cin >> key;

    AdStudent *s = list.find(key);
    if (s == nullptr)
    {
        cout << "<ERROR> ID or Phone Number is invalid" << endl;
        return;
    }

    cout << "Current: ";
    s->print();
    if (!s->modify(list))
    {
        return;
    }

    cout << "<UPDATE> ";
    s->print();
}

void AdManager::deleteStudent()
{
    cout << "Input ID or Phone Number: ";
    string key;
    cin >> key;

    AdStudent *s = list.find(key);
    if (s == nullptr)
    {
        cout << "<ERROR> ID or Phone Number is invalid" << endl;
        return;
    }

    s->print();
    cout << "will be deleted. OK? [Y/N] ";
    char confirm;
    cin >> confirm;
    if (confirm == 'Y' || confirm == 'y')
    {
        list.remove(key);
        cout << "<DELETE> Success" << endl;
    }
}