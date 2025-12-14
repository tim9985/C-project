#pragma once
#include <iostream>
#include <string>

#include "Node.h"

using namespace std;

template <typename T>
class MyList {
private:
    Node<T>* head;

public:
    MyList() : head(nullptr) {}
    ~MyList() {
        Node<T>* current = head;
        while (current != nullptr) {
            Node<T>* next = current->next;
            delete current->data;
            delete current;
            current = next;
        }
    }

    void insertSorted(T* data) {
        Node<T>* newNode = new Node<T>(data);
        
        if (head == nullptr || *data < *(head->data)) { 
            newNode->next = head;
            head = newNode;
            return;
        }

        Node<T>* current = head;
        while (current->next != nullptr && *current->next->data < *data) {
            current = current->next;
        }
        
        newNode->next = current->next;
        current->next = newNode;
    }

    bool remove(const string& key) {
        if (head == nullptr) return false;

        if (*(head->data) == key) {
            Node<T>* temp = head;
            head = head->next;
            delete temp->data;
            delete temp;
            return true;
        }

        Node<T>* current = head;
        while (current->next != nullptr) {
            if (*(current->next->data) == key) {
                Node<T>* temp = current->next;
                current->next = temp->next;
                delete temp->data;
                delete temp;
                return true;
            }
            current = current->next;
        }
        return false;
    }

    T* find(const string& key) const {
        Node<T>* current = head;
        while (current != nullptr) {
            if (*(current->data) == key) {
                return current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    T* findByPhone(const string& phone) const {
        Node<T>* current = head;
        while (current != nullptr) {
            if (current->data->getPhone() == phone) {
                return current->data;
            }
            current = current->next;
        }
        return nullptr;
    }

    Node<T>* getHead() const { 
        return head; 
    }
    
};