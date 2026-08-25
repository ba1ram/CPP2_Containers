#pragma once
#include <cstddef>
#include <initializer_list>

namespace s21 {

template <typename T>
class s21_stack {
  struct Node {
    T value;
    Node* prev;
    Node(T val, Node* p = nullptr) : value(val), prev(p) {}
  };

  Node* top_node;
  size_t size_;

 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using size_type = size_t;

  // Конструкторы
  s21_stack();
  s21_stack(std::initializer_list<value_type> const& items);
  s21_stack(const s21_stack& s);
  s21_stack(s21_stack&& s) noexcept;
  ~s21_stack();

  // Операторы
  s21_stack& operator=(s21_stack&& s) noexcept;

  // Доступ к элементам
  const_reference top() const;

  // Ёмкость
  bool empty() const;
  size_type size() const;

  // Модификаторы
  void push(const_reference value);
  void pop();
  void swap(s21_stack& other) noexcept;

  template <typename... Args>
  void insert_many_back(Args&&... args);

 private:
  void clear();
};

}  // namespace s21

#include "s21_stack.tpp"