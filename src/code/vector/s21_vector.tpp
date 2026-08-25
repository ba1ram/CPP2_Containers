#pragma once
#include <algorithm>
#include <memory>

#include "s21_vector.h"

namespace s21 {

template <typename T>
s21_vector<T>::s21_vector() : data_(nullptr), size_(0), capacity_(0) {}

template <typename T>
s21_vector<T>::s21_vector(size_type n) : size_(n), capacity_(n) {
  data_ = new value_type[n]();
}

template <typename T>
s21_vector<T>::s21_vector(std::initializer_list<value_type> const& items)
    : size_(items.size()), capacity_(items.size()) {
  data_ = new value_type[capacity_];
  std::copy(items.begin(), items.end(), data_);
}

template <typename T>
s21_vector<T>::s21_vector(const s21_vector& v)
    : size_(v.size_), capacity_(v.capacity_) {
  data_ = new value_type[capacity_];
  std::copy(v.data_, v.data_ + size_, data_);
}

template <typename T>
s21_vector<T>::s21_vector(s21_vector&& v) noexcept
    : data_(v.data_), size_(v.size_), capacity_(v.capacity_) {
  v.data_ = nullptr;
  v.size_ = v.capacity_ = 0;
}

template <typename T>
s21_vector<T>::~s21_vector() {
  delete[] data_;
}

template <typename T>
s21_vector<T>& s21_vector<T>::operator=(s21_vector&& v) noexcept {
  if (this != &v) {
    delete[] data_;
    data_ = v.data_;
    size_ = v.size_;
    capacity_ = v.capacity_;
    v.data_ = nullptr;
    v.size_ = v.capacity_ = 0;
  }
  return *this;
}

template <typename T>
typename s21_vector<T>::reference s21_vector<T>::at(size_type pos) {
  if (pos >= size_) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T>
typename s21_vector<T>::reference s21_vector<T>::operator[](size_type pos) {
  return data_[pos];
}

template <typename T>
typename s21_vector<T>::const_reference s21_vector<T>::front() const {
  return data_[0];
}

template <typename T>
typename s21_vector<T>::const_reference s21_vector<T>::back() const {
  return data_[size_ - 1];
}

template <typename T>
T* s21_vector<T>::data() noexcept {
  return data_;
}

template <typename T>
const T* s21_vector<T>::data() const noexcept {
  return data_;
}

template <typename T>
typename s21_vector<T>::iterator s21_vector<T>::begin() noexcept {
  return data_;
}

template <typename T>
typename s21_vector<T>::iterator s21_vector<T>::end() noexcept {
  return data_ + size_;
}

template <typename T>
typename s21_vector<T>::const_iterator s21_vector<T>::begin() const noexcept {
  return data_;
}

template <typename T>
typename s21_vector<T>::const_iterator s21_vector<T>::end() const noexcept {
  return data_ + size_;
}

template <typename T>
typename s21_vector<T>::const_iterator s21_vector<T>::cbegin() const noexcept {
  return data_;
}

template <typename T>
typename s21_vector<T>::const_iterator s21_vector<T>::cend() const noexcept {
  return data_ + size_;
}

template <typename T>
bool s21_vector<T>::empty() const noexcept {
  return size_ == 0;
}

template <typename T>
typename s21_vector<T>::size_type s21_vector<T>::size() const noexcept {
  return size_;
}

template <typename T>
typename s21_vector<T>::size_type s21_vector<T>::capacity() const noexcept {
  return capacity_;
}

template <typename T>
void s21_vector<T>::reserve(size_type new_cap) {
  if (new_cap > capacity_) {
    reallocate(new_cap);
  }
}

template <typename T>
void s21_vector<T>::shrink_to_fit() {
  if (size_ < capacity_) {
    reallocate(size_);
  }
}

template <typename T>
void s21_vector<T>::clear() noexcept {
  size_ = 0;
}

template <typename T>
typename s21_vector<T>::iterator s21_vector<T>::insert(const_iterator pos,
                                                       const_reference value) {
  if (pos < begin() || pos > end()) {
    throw std::out_of_range("Iterator out of range");
  }
  size_type offset = pos - begin();
  if (size_ == capacity_) {
    reserve(capacity_ ? capacity_ * 2 : 1);
  }
  iterator it = begin() + offset;
  std::move_backward(it, end(), end() + 1);
  *it = value;
  ++size_;
  return it;
}

template <typename T>
void s21_vector<T>::erase(iterator pos) {
  if (pos < begin() || pos >= end()) {
    throw std::out_of_range("Iterator out of range");
  }
  std::move(pos + 1, end(), pos);
  --size_;
}

template <typename T>
void s21_vector<T>::push_back(const_reference value) {
  if (size_ == capacity_) {
    reserve(capacity_ ? capacity_ * 2 : 1);
  }
  data_[size_++] = value;
}

template <typename T>
void s21_vector<T>::push_back(value_type&& value) {
  if (size_ == capacity_) {
    reserve(capacity_ ? capacity_ * 2 : 1);
  }
  data_[size_++] = std::move(value);
}

template <typename T>
void s21_vector<T>::pop_back() {
  --size_;
}

template <typename T>
void s21_vector<T>::swap(s21_vector& other) noexcept {
  std::swap(data_, other.data_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

template <typename T>
template <typename... Args>
typename s21_vector<T>::iterator s21_vector<T>::insert_many(const_iterator pos,
                                                            Args&&... args) {
  size_type index = pos - begin();
  int dummy[] = {0, (push_back(std::forward<Args>(args)), 0)...};
  (void)dummy;  // Подавляем предупреждение о неиспользуемой переменной

  if (sizeof...(Args) > 0) {
    // Перемещаем добавленные элементы в нужную позицию
    std::rotate(begin() + index, end() - sizeof...(Args), end());
  }
  return begin() + index;
}

template <typename T>
template <typename... Args>
void s21_vector<T>::insert_many_back(Args&&... args) {
  (push_back(std::forward<Args>(args)), ...);
}

template <typename T>
void s21_vector<T>::reallocate(size_type new_cap) {
  value_type* new_data = new value_type[new_cap];
  std::move(begin(), end(), new_data);
  delete[] data_;
  data_ = new_data;
  capacity_ = new_cap;
}

template <typename T>
typename s21_vector<T>::const_reference s21_vector<T>::operator[](
    size_type pos) const {
  return data_[pos];
}

template <typename T>
void s21_vector<T>::resize(size_type count) {
  if (count > capacity_) {
    reallocate(count);
  }
  size_ = count;
}

template <typename T>
void s21_vector<T>::resize(size_type count, const value_type& value) {
  size_type old_size = size_;
  if (count > capacity_) {
    reallocate(count);
  }
  size_ = count;
  for (size_type i = old_size; i < size_; ++i) {
    data_[i] = value;
  }
}

}  // namespace s21
