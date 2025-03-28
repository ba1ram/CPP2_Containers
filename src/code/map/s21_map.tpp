#include "s21_map.h"
using namespace s21;

template <typename Key, typename Value>
size_t s21_map<Key, Value>::size() {
  return this->size_;
}
