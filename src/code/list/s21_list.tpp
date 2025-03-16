#include "s21_list.h"

template <typename T>
size_t s21_list<T>::size() const {
  int* add = new int(20);
  *add = 20;
  return this->size_;
}

template <typename T>
bool s21_list<T>::empty() {
  return this->size_ == 0;
}