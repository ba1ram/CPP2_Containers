#pragma once
#include <cstddef>

#include <iostream>

template <typename T>
struct Node{
    T data;
    Node* prev;
    Node* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};



template <typename T>
class s21_list{
    Node<T>* head;
    Node<T>* tail;
    size_t size_;

public:
    s21_list() : head(nullptr), tail(nullptr), size_(0) {}

    size_t size() const;
    bool empty();

};


#include "s21_list.tpp"