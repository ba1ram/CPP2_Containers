#pragma once
#include <cstddef>

namespace s21 {

template <typename T>
class s21_list {
 private:
  struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
  };

  class Iterator {
   public:
    Iterator(Node* node) : current(node) {}
    T& operator*() { return current->data; }
    Iterator& operator++() {
      current = current->next;
      return *this;
    }
    bool operator!=(const Iterator& other) const {
      return current != other.current;
    }
    Node* getCurrent() const { return current; }

   private:
    Node* current;
  };

  Node* head;
  Node* tail;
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
  T& front();
  T& back();
  void insert(Iterator pos, const T& value);
  //  void erase(iterator pos);

  Iterator begin() { return Iterator(head); }
  Iterator end() { return Iterator(nullptr); }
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