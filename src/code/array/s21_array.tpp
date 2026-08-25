#include "s21_array.h"

namespace s21 {

template <typename T, size_t N>
s21_array<T, N>::s21_array() {
  if (N > 0) {
    for (size_type i = 0; i < N; ++i) {
      data_[i] = value_type{};  // Инициализация значением по умолчанию
    }
  }
}

template <typename T, size_t N>
s21_array<T, N>::s21_array(std::initializer_list<value_type> const& items) {
  if (items.size() != N) {
    throw std::invalid_argument("Invalid initializer list size");
  }
  std::copy(items.begin(), items.end(), data_);
}

template <typename T, size_t N>
typename s21_array<T, N>::reference s21_array<T, N>::operator[](size_type pos) {
  return data_[pos];
}

template <typename T, size_t N>
typename s21_array<T, N>::const_reference s21_array<T, N>::operator[](
    size_type pos) const {
  return data_[pos];
}

template <typename T, size_t N>
typename s21_array<T, N>::reference s21_array<T, N>::at(size_type pos) {
  if (pos >= N) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T, size_t N>
typename s21_array<T, N>::const_reference s21_array<T, N>::at(
    size_type pos) const {
  if (pos >= N) {
    throw std::out_of_range("Index out of range");
  }
  return data_[pos];
}

template <typename T, size_t N>
typename s21_array<T, N>::const_reference s21_array<T, N>::front() const {
  return data_[0];
}

template <typename T, size_t N>
typename s21_array<T, N>::const_reference s21_array<T, N>::back() const {
  return data_[N - 1];
}

template <typename T, size_t N>
typename s21_array<T, N>::iterator s21_array<T, N>::data() noexcept {
  return data_;
}

template <typename T, size_t N>
typename s21_array<T, N>::const_iterator s21_array<T, N>::data()
    const noexcept {
  return data_;
}

template <typename T, size_t N>
typename s21_array<T, N>::iterator s21_array<T, N>::begin() noexcept {
  return data_;
}

template <typename T, size_t N>
typename s21_array<T, N>::iterator s21_array<T, N>::end() noexcept {
  return data_ + N;
}

template <typename T, size_t N>
typename s21_array<T, N>::const_iterator s21_array<T, N>::begin()
    const noexcept {
  return data_;
}

template <typename T, size_t N>
typename s21_array<T, N>::const_iterator s21_array<T, N>::end() const noexcept {
  return data_ + N;
}

template <typename T, size_t N>
typename s21_array<T, N>::const_iterator s21_array<T, N>::cbegin()
    const noexcept {
  return data_;
}

template <typename T, size_t N>
typename s21_array<T, N>::const_iterator s21_array<T, N>::cend()
    const noexcept {
  return data_ + N;
}

template <typename T, size_t N>
bool s21_array<T, N>::empty() const noexcept {
  return N == 0;
}

template <typename T, size_t N>
typename s21_array<T, N>::size_type s21_array<T, N>::size() const noexcept {
  return N;
}

template <typename T, size_t N>
typename s21_array<T, N>::size_type s21_array<T, N>::max_size() const noexcept {
  return N;
}

template <typename T, size_t N>
void s21_array<T, N>::swap(s21_array& other) noexcept {
  for (size_type i = 0; i < N; ++i) {
    std::swap(data_[i], other.data_[i]);
  }
}

template <typename T, size_t N>
void s21_array<T, N>::fill(const_reference value) {
  for (size_type i = 0; i < N; ++i) {
    data_[i] = value;
  }
}

}  // namespace s21