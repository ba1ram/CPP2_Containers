#include "s21_list.h"

template <typename T>
s21_list<T>::~s21_list() {
  this->clear();
}

template <typename T>
size_t s21_list<T>::size() const {
  return this->size_;
}

template <typename T>
bool s21_list<T>::empty() {
  return this->size_ == 0;
}

template <typename T>
void s21_list<T>::clear() {
  while (head != nullptr) {
    Node<T>* temp = head;
    head = head->next;
    delete temp;
  }
  tail = nullptr;
  size_ = 0;
}

template <typename T>
void s21_list<T>::push_back(const T& value) {
  Node<T>* newNode = new Node(value);
  if (tail == nullptr) {
    head = tail = newNode;
  } else {
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
  }
  size_++;
}

template <typename T>
void s21_list<T>::push_front(const T& value) {
  Node<T>* newNode = new Node(value);
  if (head == nullptr) {
    tail = head = newNode;
  } else {
    head->prev = newNode;
    newNode->next = head;
    head = newNode;
  }
  size_++;
}