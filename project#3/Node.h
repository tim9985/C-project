#pragma once

#include <cstddef>

template <typename T>
class Node {
public:
    T* data;
    Node<T>* next;

    explicit Node(T* d) : data(d), next(nullptr) {} // explicit 형 변환 안전장치
};
