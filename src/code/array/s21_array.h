#pragma once
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace s21 {

template <typename T, size_t N>
class s21_array {
  T data_[N];

 public:
  using value_type = T;
  using reference = T &;
  using const_reference = const T &;
  using iterator = T *;
  using const_iterator = const T *;
  using size_type = size_t;

  // Конструкторы
  s21_array();
  s21_array(std::initializer_list<value_type> const &items);
  s21_array(const s21_array &a) = default;
  s21_array(s21_array &&a) = default;
  ~s21_array() = default;

  // Операторы
  s21_array &operator=(s21_array &&a) = default;
  reference operator[](size_type pos);
  const_reference operator[](size_type pos) const;

  // Доступ к элементам
  reference at(size_type pos);
  const_reference at(size_type pos) const;
  const_reference front() const;
  const_reference back() const;
  iterator data() noexcept;
  const_iterator data() const noexcept;

  // Итераторы
  iterator begin() noexcept;
  iterator end() noexcept;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;
  const_iterator cbegin() const noexcept;
  const_iterator cend() const noexcept;

  // Ёмкость
  bool empty() const noexcept;
  size_type size() const noexcept;
  size_type max_size() const noexcept;

  // Операции
  void swap(s21_array &other) noexcept;
  void fill(const_reference value);
};

}  // namespace s21

#include "s21_array.tpp"