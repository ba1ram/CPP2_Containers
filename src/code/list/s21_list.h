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
    size_t size;

public:
    s21_list() : head(nullptr), tail(nullptr), size(0) {}

    void test_method();











};


#include "s21_list.tpp"