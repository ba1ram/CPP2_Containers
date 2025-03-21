#pragma once
#include <cstddef>
#include <iostream>

namespace s21 {

template <typename T>
struct Node {
  T data;
  Node* prev;
  Node* next;

  Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template <typename T>
class s21_list {
  Node<T>* head;
  Node<T>* tail;
  size_t size_;

 public:
  s21_list() : head(nullptr), tail(nullptr), size_(0) {}
  // s21_list(const List& other); // Конструктор копирования
  // s21_list(List&& other) noexcept; // Конструктор перемещения
  ~s21_list();  // Деструктор

  // List& operator=(const List& other); // Копирующее присваивание
  // List& operator=(List&& other) noexcept; // Перемещающее присваивание

  // bool operator==(const List& other) const;
  // bool operator!=(const List& other) const;

  void push_back(const T& value);
  void push_front(const T& value);
  void pop_back();
  void pop_front();
  // T& front();
  //  T& back();
  //  void insert(iterator pos, const T& value);
  //  void erase(iterator pos);

  // iterator begin();
  // iterator end();
  // const_iterator cbegin() const;
  // const_iterator cend() const;
  // reverse_iterator rbegin();
  // reverse_iterator rend();

  // void swap(List& other);
  // void merge(List& other);
  // void sort();
  // void reverse();

  size_t size() const;
  bool empty();
  void clear();
};

}  // namespace s21

#include "s21_list.tpp"