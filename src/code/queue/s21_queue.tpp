#include "s21_queue.h"
using namespace s21;

template <typename T>
size_t s21_queue<T>::size() const {
  return data.size();
}