#include "StudentNode.h"
#include <iostream>

using namespace std;

StudentNode::StudentNode(int stuID, string& name, string& teamID, StudentNode* target){
    this->stuID = stuID;
    this->name = name;
    this->teamID = teamID;
    this->nextStu = nullptr;
    this->nextPeer = target;
}

StudentNode::~StudentNode(){
    // StudentList에서 delete를 처리
}

int StudentNode::getStuID() const{
    return stuID;
}

string StudentNode::getName() const{
    return name;
}

string StudentNode::getTeamID() const{
    return teamID;
}


StudentNode* StudentNode::getNextStu() const {
    return nextStu;
}

void StudentNode::setNextStu(StudentNode* next){
    this->nextStu = next;
}

StudentNode* StudentNode::getNextPeer() const {
    return nextPeer;
}

void StudentNode::setNextPeer(StudentNode* next) {
    this->nextPeer = next;
}