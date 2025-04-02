#pragma once
#include <stdexcept>

#include "s21_stack.h"

namespace s21 {

template <typename T>
s21_stack<T>::s21_stack() : top_node(nullptr), size_(0) {}

template <typename T>
s21_stack<T>::s21_stack(std::initializer_list<value_type> const& items)
    : s21_stack() {
  for (const auto& item : items) {
    push(item);
  }
}

template <typename T>
s21_stack<T>::s21_stack(const s21_stack& s) : s21_stack() {
  if (!s.empty()) {
    Node* current = s.top_node;
    s21_stack<T> temp;
    while (current) {
      temp.push(current->value);
      current = current->prev;
    }
    while (!temp.empty()) {
      push(temp.top());
      temp.pop();
    }
  }
}

template <typename T>
s21_stack<T>::s21_stack(s21_stack&& s) noexcept
    : top_node(s.top_node), size_(s.size_) {
  s.top_node = nullptr;
  s.size_ = 0;
}

template <typename T>
s21_stack<T>::~s21_stack() {
  clear();
}

template <typename T>
s21_stack<T>& s21_stack<T>::operator=(s21_stack&& s) noexcept {
  if (this != &s) {
    clear();
    top_node = s.top_node;
    size_ = s.size_;
    s.top_node = nullptr;
    s.size_ = 0;
  }
  return *this;
}

template <typename T>
typename s21_stack<T>::const_reference s21_stack<T>::top() const {
  if (empty()) {
    throw std::out_of_range("Stack is empty");
  }
  return top_node->value;
}

template <typename T>
bool s21_stack<T>::empty() const {
  return size_ == 0;
}

template <typename T>
typename s21_stack<T>::size_type s21_stack<T>::size() const {
  return size_;
}

template <typename T>
void s21_stack<T>::push(const_reference value) {
  top_node = new Node(value, top_node);
  ++size_;
}

template <typename T>
void s21_stack<T>::pop() {
  if (empty()) {
    throw std::out_of_range("Stack is empty");
  }
  Node* temp = top_node;
  top_node = top_node->prev;
  delete temp;
  --size_;
}

template <typename T>
void s21_stack<T>::swap(s21_stack& other) noexcept {
  std::swap(top_node, other.top_node);
  std::swap(size_, other.size_);
}

template <typename T>
void s21_stack<T>::clear() {
  while (!empty()) {
    pop();
  }
}

template <typename T>
template <typename... Args>
void s21_stack<T>::insert_many_back(Args&&... args) {
  // Используем fold expression для добавления всех аргументов
  (push(std::forward<Args>(args)), ...);
}

}  // namespace s21