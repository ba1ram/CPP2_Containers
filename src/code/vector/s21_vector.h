#pragma once
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>

namespace s21 {

template <typename T>
class s21_vector {
  T* data_;
  size_t size_;
  size_t capacity_;

 public:
  using value_type = T;
  using reference = T&;
  using const_reference = const T&;
  using iterator = T*;
  using const_iterator = const T*;
  using size_type = size_t;

  // Конструкторы
  s21_vector();
  explicit s21_vector(size_type n);
  s21_vector(std::initializer_list<value_type> const& items);
  s21_vector(const s21_vector& v);
  s21_vector(s21_vector&& v) noexcept;
  ~s21_vector();

  // Операторы
  s21_vector& operator=(s21_vector&& v) noexcept;
  reference operator[](size_type pos);

  // Добавляем в публичную часть класса:
  const_reference operator[](size_type pos) const;
  void resize(size_type count);
  void resize(size_type count, const value_type& value);

  // Доступ к элементам
  reference at(size_type pos);
  const_reference front() const;
  const_reference back() const;
  T* data() noexcept;
  const T* data() const noexcept;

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
  size_type capacity() const noexcept;
  void reserve(size_type new_cap);
  void shrink_to_fit();

  // Модификаторы
  void clear() noexcept;
  iterator insert(const_iterator pos, const_reference value);
  void erase(iterator pos);
  void push_back(const_reference value);
  void push_back(value_type&& value);
  void pop_back();
  void swap(s21_vector& other) noexcept;

  // Новые методы
  template <typename... Args>
  iterator insert_many(const_iterator pos, Args&&... args);

  template <typename... Args>
  void insert_many_back(Args&&... args);

 private:
  void reallocate(size_type new_cap);
};

}  // namespace s21

#include "s21_vector.tpp"