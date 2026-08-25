#pragma once
#include <cstddef>

namespace s21 {

template <typename T>
class s21_list {
 private:
  struct Node {
    T data;
    Node* prev;
    Node* next;

    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
  };

  class Iterator {
   public:
    Iterator(Node* node) : current(node) {}
    T& operator*() { return current->data; }
    Iterator& operator++() {
      current = current->next;
      return *this;
    }
    Iterator operator++(int) {
      Iterator tmp = *this;
      current = current->next;
      return tmp;
    }
    Iterator& operator--() {
      current = current->prev;
      return *this;
    }
    bool operator!=(const Iterator& other) const {
      return current != other.current;
    }
    bool operator==(const Iterator& other) const {
      return current == other.current;
    }

    Iterator const_cast_to_iterator() const {
      return Iterator(const_cast<Node*>(current));
    }

    Node* getCurrent() const { return current; }

   private:
    Node* current;
  };

  class Const_Iterator {
   public:
    // Конструктор
    Const_Iterator(const Node* node) : current(node) {}
    // Оператор разыменования (константный)
    const T& operator*() const { return current->data; }
    // Префиксный инкремент
    Const_Iterator& operator++() {
      current = current->next;
      return *this;
    }
    // Постфиксный инкремент
    Const_Iterator operator++(int) {
      Const_Iterator temp = *this;
      ++(*this);
      return temp;
    }
    // Оператор неравенства
    bool operator!=(const Const_Iterator& other) const {
      return current != other.current;
    }
    // Оператор равенства
    bool operator==(const Const_Iterator& other) const {
      return current == other.current;
    }
    Const_Iterator const_cast_to_iterator() const {
      return Const_Iterator(const_cast<Node*>(current));
    }
    // Метод для получения текущего узла (константный)
    const Node* getCurrent() const { return current; }

   private:
    const Node* current;  // Указатель на константный узел
  };

  Node* head;
  Node* tail;
  size_t size_;

 public:
  s21_list() : head(nullptr), tail(nullptr), size_(0) {}
  s21_list(const s21_list& other);
  s21_list(s21_list&& other) noexcept;
  s21_list(size_t n);
  s21_list(std::initializer_list<T> const& items);

  ~s21_list();  // Деструктор

  s21_list& operator=(const s21_list& other);  // Копирующее присваивание
  s21_list<T>& operator=(s21_list&& other) noexcept;

  void push_back(const T& value);
  void push_front(const T& value);
  void pop_back();
  void pop_front();
  T& front();
  T& back();
  const T& front() const;
  const T& back() const;
  void insert(Iterator pos, const T& value);
  void erase(Iterator pos);

  Iterator begin() { return Iterator(head); }
  Iterator end() { return Iterator(nullptr); }
  Const_Iterator cbegin() const { return Const_Iterator(head); };
  Const_Iterator cend() const { return Const_Iterator(nullptr); };

  void swap(s21_list& other);
  void merge(s21_list& other);

  template <typename... Args>
  Iterator insert_many(Iterator pos, Args&&... args);

  template <typename... Args>
  void insert_many_back(Args&&... args);

  template <typename... Args>
  void insert_many_front(Args&&... args);

  size_t size() const;
  bool empty();
  void clear();
};

}  // namespace s21

#include "s21_list.tpp"