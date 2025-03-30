#include "s21_queue.h"
using namespace s21;

template <typename T>
size_t s21_queue<T>::size() const {
  return data.size();
}

template <typename T>
bool s21_queue<T>::empty() {
  return data.size() == 0;
}

template <typename T>
s21_queue<T>& s21_queue<T>::operator=(s21_queue<T>&& q) noexcept {
  if (this != &q) {
    data = std::move(q.data);
  }
  return *this;
}

template <typename T>
typename s21_queue<T>::const_reference s21_queue<T>::front() const {
  return data.front();  // Предполагаем, что s21_list::front() реализован
}

template <typename T>
typename s21_queue<T>::const_reference s21_queue<T>::back() const {
  return data.back();  // Предполагаем, что s21_list::back() реализован
}

template <typename T>
void s21_queue<T>::push(const_reference value) {
  data.push_back(value);  // Предполагаем, что s21_list имеет push_back()
}

template <typename T>
void s21_queue<T>::pop() {
  if (empty()) {
    throw std::out_of_range("Queue is empty!");
  }
  data.pop_front();  // Предполагаем, что s21_list имеет pop_front()
}

template <typename T>
void s21_queue<T>::swap(s21_queue& other) noexcept {
  data.swap(other.data);  // Предполагаем, что s21_list имеет swap()
}

template <typename T>
template <typename... Args>
void s21_queue<T>::insert_many_back(Args&&... args) {
  (data.push_back(std::forward<Args>(args)), ...);
}