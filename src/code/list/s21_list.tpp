#include "s21_list.h"

using namespace s21;

template <typename T>
s21_list<T>::~s21_list() {
  this->clear();
}

template <typename T>
size_t s21_list<T>::size() const {
  return this->size_;
}

template <typename T>
bool s21_list<T>::empty() {
  return this->size_ == 0;
}

template <typename T>
void s21_list<T>::clear() {
  while (head != nullptr) {
    Node* temp = head;
    head = head->next;
    delete temp;
  }
  tail = nullptr;
  size_ = 0;
}

template <typename T>
void s21_list<T>::push_back(const T& value) {
  Node* newNode = new Node(value);
  if (tail == nullptr) {
    head = tail = newNode;
  } else {
    tail->next = newNode;
    newNode->prev = tail;
    tail = newNode;
  }
  size_++;
}

template <typename T>
void s21_list<T>::push_front(const T& value) {
  Node* newNode = new Node(value);
  if (head == nullptr) {
    tail = head = newNode;
  } else {
    head->prev = newNode;
    newNode->next = head;
    head = newNode;
  }
  size_++;
}

template <typename T>
void s21_list<T>::pop_back() {
  if (tail != nullptr) {
    Node* temp = tail;
    if (tail->prev != nullptr) {
      tail = tail->prev;
      tail->next = nullptr;
    } else {
      head = tail = nullptr;
    }
    delete temp;
    size_--;
  }
}

template <typename T>
void s21_list<T>::pop_front() {
  if (head != nullptr) {
    Node* temp = head;
    if (head->next != nullptr) {
      head = head->next;
      head->prev = nullptr;
    } else {
      head = tail = nullptr;
    }
    delete temp;
    size_--;
  }
}

template <typename T>
T& s21_list<T>::front() {
  if (head == nullptr) {
    throw std::out_of_range("List is empty");
  }
  return head->data;
}

template <typename T>
T& s21_list<T>::back() {
  if (tail == nullptr) {
    throw std::out_of_range("List is empty");
  }
  return tail->data;
}

template <typename T>
void s21_list<T>::insert(Iterator pos, const T& value) {
  Node* newNode = new Node(value);
  Node* current = pos.getCurrent();

  if (current == nullptr) {
    if (tail != nullptr) {
      tail->next = newNode;
      newNode->prev = tail;
      tail = newNode;
    } else {
      head = tail = newNode;
    }
  } else {
    newNode->next = current;
    newNode->prev = current->prev;

    if (current->prev != nullptr) {
      current->prev->next = newNode;
    } else {
      head = newNode;
    }

    current->prev = newNode;
  }

  size_++;
}

template <typename T>
void s21_list<T>::erase(Iterator pos) {
  Node* current = pos.getCurrent();  // Исправлено: curret -> current
  if (current != nullptr) {
    if (current->prev != nullptr) {
      current->prev->next =
          current->next;  // Связываем предыдущий узел с следующим
    } else {
      head = current->next;  // Если current — это голова, обновляем head
    }

    if (current->next != nullptr) {
      current->next->prev =
          current->prev;  // Связываем следующий узел с предыдущим
    } else {
      tail = current->prev;  // Если current — это хвост, обновляем tail
    }

    delete current;  // Удаляем узел
    size_--;         // Уменьшаем размер списка
  }
}