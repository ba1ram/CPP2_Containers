#pragma once
#include "../list/s21_list.h"

namespace s21 {

template <typename T>
class s21_queue {
  s21_list<T> data;

 public:
  size_t size() const;
};

}  // namespace s21

#include "s21_queue.tpp"