#pragma once
#include "../list/s21_list.h"

namespace s21 {

template <typename T>
class s21_queue {
  s21_list<T> data;

 public:
  using const_reference = const T &;

  s21_queue() : data() {}
  s21_queue(std::initializer_list<T> const &items) : data(items) {}
  s21_queue(const s21_queue &q) : data(q.data) {}
  s21_queue(s21_queue &&q) noexcept : data(std::move(q.data)) {}
  ~s21_queue() { data.clear(); }

  s21_queue &operator=(s21_queue &&q) noexcept;
  const_reference front() const;
  const_reference back() const;

  void push(const_reference value);
  void pop();

  void swap(s21_queue &other) noexcept;

  template <typename... Args>
  void insert_many_back(Args &&...args);

  size_t size() const;
  bool empty();
};

}  // namespace s21

#include "s21_queue.tpp"