#include "StudentNode.h"
#include "StudentList.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <cstdint> 

using namespace std;

// #define DEBUG_MEMORY 

#ifdef DEBUG_MEMORY
void printMemoryAddress(StudentNode* node, const string& msg) {
    cout << msg << ": 0x" << hex << (uintptr_t)node << dec << endl; 
}
#else

#endif


StudentList::StudentList()
{
    this->head = nullptr;
    this->minStuID = 0;
    this->maxStuID = 0;
    this->totalStudents = 0;
    this->totalTeams = 0;
}

StudentList::~StudentList()
{
    StudentNode* current = head;
    while(current != nullptr){
        StudentNode* next = current->getNextStu();
#ifdef DEBUG_MEMORY
        printMemoryAddress(current, "Delete StudentNode (~StudentList)");
#endif
        delete current;
        current = next;
    }
    this->head = nullptr;
}

void StudentList::addStudent(StudentNode *newStu)
{
    if (head == nullptr || newStu->getStuID() < head->getStuID())
    {
        newStu->setNextStu(head);
        head = newStu;
    }
    else
    {
        StudentNode *prev = head;
        while (prev->getNextStu() != nullptr && prev->getNextStu()->getStuID() < newStu->getStuID())
        {
            prev = prev->getNextStu();
        }
        
        newStu->setNextStu(prev->getNextStu());
        prev->setNextStu(newStu);
    }

    this->totalStudents++;
    
    StudentNode *existingPeer = nullptr;
    StudentNode *current = head;

    // teamLink() 모듈화 할수 있음
    while (current != nullptr) {
        if (current != newStu && current->getTeamID() == newStu->getTeamID()) {
            existingPeer = current;
            break;
        }
        current = current->getNextStu();
    }

    if (existingPeer != nullptr) {
        newStu->setNextPeer(existingPeer->getNextPeer()); 
        existingPeer->setNextPeer(newStu);
    } else {
        newStu->setNextPeer(newStu);
        this->totalTeams++; 
    }
}

// void StudentList::linkTeam(){
//     this->totalTeams = 0;

//     if (head == nullptr) return;

//     StudentNode* current = head;
    
//     while(current != nullptr){
//         current->setNextPeer(nullptr);
//         current = current->getNextStu();
//     }
    
//     current = head;
//     while(current != nullptr){
//         if (current->getNextPeer() == nullptr) { 
//             string currentTeamID = current->getTeamID();
//             StudentNode* teamHead = current;
//             StudentNode* teamTail = current;
//             StudentNode* peer = current->getNextStu();

//             while(peer != nullptr){
//                 if(peer->getTeamID() == currentTeamID && peer->getNextPeer() == nullptr){
//                     teamTail->setNextPeer(peer);
//                     teamTail = peer;
//                 }
//                 peer = peer->getNextStu();
//             }
            
//             teamTail->setNextPeer(teamHead); 
//             this->totalTeams++;
//         }
//         current = current->getNextStu();
//     }
// }

void StudentList::disconnectFromTeam(StudentNode* deletedNode)
{
    if (deletedNode == nullptr) return;

    StudentNode *teamPrev = deletedNode;
    
    while (teamPrev->getNextPeer() != deletedNode && teamPrev->getNextPeer() != nullptr) {
        teamPrev = teamPrev->getNextPeer(); //한 바퀴 삥 돌아서 내 바로 등 뒤에 있는 사람이 나올 때까지
    }
    
    if (teamPrev == deletedNode) {
        this->totalTeams--; 
    } else if (teamPrev->getNextPeer() == deletedNode) {
        teamPrev->setNextPeer(deletedNode->getNextPeer());
    } 

    deletedNode->setNextPeer(nullptr); 
}


void StudentList::removeStuByStuID(int stuID)
{
    if(head == nullptr){
        cout << "목록이 비어있습니다." << endl;
        return;
    }

    StudentNode* deletingTarget = nullptr; // 마지막에 메모리 해제를 위
    StudentNode* prev = nullptr;

    if(head->getStuID() == stuID){ // 맨 앞노드 제거
        deletingTarget = head;
        head = head->getNextStu();
    } else {
        prev = head;
        while (prev->getNextStu() != nullptr) {
            if(prev->getNextStu()->getStuID() == stuID){
                deletingTarget = prev->getNextStu();
                prev->setNextStu(deletingTarget->getNextStu()); 
                break;
            }
            prev = prev->getNextStu();
        }
    }

    if(deletingTarget != nullptr){
        disconnectFromTeam(deletingTarget); 
        
#ifdef DEBUG_MEMORY
        printMemoryAddress(deletingTarget, "Delete StudentNode (removeStuByStuID)");
#endif
        delete deletingTarget;
        this->totalStudents--;
    } else {
        cout << "학번 " << stuID << "의 학생을 찾을 수 없습니다." << endl;
    }
}
void StudentList::printList()
{
    StudentNode* current = head;

    while (current != nullptr) {
        
#ifdef DEBUG_MEMORY
        cout << "[Addr: 0x" << hex << (uintptr_t)current << dec << "] "; 
#endif
        
        cout << current->getStuID() << " " << current->getName() << " ([" << current->getTeamID() << "]";
        
        StudentNode* peer = current; 
        
        if (peer->getNextPeer() != nullptr) {
            peer = peer->getNextPeer(); 
            
            while (peer != current) { 
                cout << " " << peer->getStuID() << " " << peer->getName();
                peer = peer->getNextPeer();
            }
        }
        cout << ")" << endl; 

        current = current->getNextStu();
    }
}

void StudentList::LoadFromFile(const string &filename)
{
    ifstream inStream(filename);

    if (!inStream.is_open()) {
        cerr << "파일 읽기 오류: " << filename << endl;
        return;
    }

    inStream >> minStuID >> maxStuID;
    inStream >> totalStudents >> totalTeams;

    char c;
    while (inStream.get(c) && c != '\n') {
    }


    int stuID;
    string teamID, line;
    int initialTotalStudents = totalStudents;

    StudentNode* current = head;
    while(current != nullptr){
        StudentNode* next = current->getNextStu();
#ifdef DEBUG_MEMORY
        printMemoryAddress(current, "Delete StudentNode (LoadFromFile cleanup)");
#endif
        delete current;
        current = next;
    }
    head = nullptr;
    this->totalStudents = 0;
    this->totalTeams = 0;
    
    for (int i = 0; i < initialTotalStudents; i++)
    {
        if (!getline(inStream, line)) break; 

        stringstream ss(line);
        string name;

        if (!(ss >> stuID >> teamID)) continue; 

        if (ss.rdbuf()->in_avail() > 0) {
            getline(ss >> ws, name); 
        }
        
        StudentNode *newStudent = new StudentNode(stuID, name, teamID, nullptr); 

#ifdef DEBUG_MEMORY
        printMemoryAddress(newStudent, "New StudentNode (LoadFromFile)");
#endif
        addStudent(newStudent); 
    }

    inStream.close();

}

void StudentList::SaveToFile(const string &filename)
{
    ofstream outStream(filename);

    if (!outStream.is_open()) {
        cerr << "파일 쓰기 오류: " << filename << endl;
        return;
    }

    outStream << minStuID << " " << maxStuID << endl; 

    outStream << totalStudents << " " << totalTeams << endl;

    StudentNode *current = head;
    while (current != nullptr)
    {
        outStream << current->getStuID() << " " << current->getTeamID() << " " << current->getName() << endl;
        current = current->getNextStu();
    }

    outStream.close();
    cout << filename << "에 현재 목록을 저장했습니다." << endl;
}