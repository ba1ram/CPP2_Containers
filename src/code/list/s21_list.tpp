#include "s21_list.h"

using namespace s21;

template <typename T>
s21_list<T>::s21_list(const s21_list& other)
    : head(nullptr), tail(nullptr), size_(0) {
  // Поэлементно копируем данные из other в текущий список
  for (const Node* curr = other.head; curr != nullptr; curr = curr->next) {
    push_back(curr->data);
  }
}
template <typename T>
s21_list<T>::s21_list(s21_list&& other) noexcept
    : head(other.head), tail(other.tail), size_(other.size_) {
  // Обнуляем other, чтобы деструктор не удалил узлы
  other.head = nullptr;
  other.tail = nullptr;
  other.size_ = 0;
}
template <typename T>
s21_list<T>::s21_list(size_t n) : head(nullptr), tail(nullptr), size_(0) {
  for (size_t i = 0; i < n; ++i) {
    push_back(T());  // Добавляем элемент со значением по умолчанию
  }
}
template <typename T>
s21_list<T>::s21_list(std::initializer_list<T> const& items)
    : head(nullptr), tail(nullptr), size_(0) {
  for (const auto& item : items) {
    push_back(item);  // Добавляем элементы один за другим
  }
}

template <typename T>
s21_list<T>::~s21_list() {
  this->clear();
}

template <typename T>
s21_list<T>& s21_list<T>::operator=(const s21_list& other) {
  if (this != &other) {  // Проверка на самоприсваивание
    clear();             // Удаляем текущие элементы

    // Копируем элементы из other
    for (const Node* curr = other.head; curr != nullptr; curr = curr->next) {
      push_back(curr->data);
    }
  }
  return *this;  // Поддержка цепочки присваиваний
}
template <typename T>
s21_list<T>& s21_list<T>::operator=(s21_list&& other) noexcept {
  if (this != &other) {  // Проверка на самоприсваивание
    clear();             // Очищаем текущие данные

    // "Перехватываем" данные из other
    head = other.head;
    tail = other.tail;
    size_ = other.size_;

    // Обнуляем other, чтобы деструктор не удалил данные
    other.head = nullptr;
    other.tail = nullptr;
    other.size_ = 0;
  }
  return *this;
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
const T& s21_list<T>::front() const {
  if (!head) throw std::out_of_range("List is empty");
  return head->data;
}

template <typename T>
const T& s21_list<T>::back() const {
  if (!tail) throw std::out_of_range("List is empty");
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

template <typename T>
void s21_list<T>::swap(s21_list& other) {
  // Обмен указателями на голову
  std::swap(head, other.head);

  // Обмен указателями на хвост
  std::swap(tail, other.tail);

  // Обмен размерами
  std::swap(size_, other.size_);
}

template <typename T>
void s21_list<T>::merge(s21_list& other) {
  if (this == &other) {
    return;  // Нельзя объединить список с самим собой
  }

  // Создаем временный список для результата
  s21_list<T> merged;

  // Итераторы для обоих списков
  Node* curr1 = head;
  Node* curr2 = other.head;

  // Слияние двух отсортированных списков
  while (curr1 != nullptr && curr2 != nullptr) {
    if (curr1->data <= curr2->data) {
      merged.push_back(curr1->data);
      curr1 = curr1->next;
    } else {
      merged.push_back(curr2->data);
      curr2 = curr2->next;
    }
  }

  // Добавляем оставшиеся элементы из первого списка
  while (curr1 != nullptr) {
    merged.push_back(curr1->data);
    curr1 = curr1->next;
  }

  // Добавляем оставшиеся элементы из второго списка
  while (curr2 != nullptr) {
    merged.push_back(curr2->data);
    curr2 = curr2->next;
  }

  // Заменяем текущий список на merged
  clear();
  head = merged.head;
  tail = merged.tail;
  size_ = merged.size_;

  // "Обнуляем" merged, чтобы деструктор не удалил узлы
  merged.head = nullptr;
  merged.tail = nullptr;
  merged.size_ = 0;

  other.clear();
}

// insert_many для Iterator
template <typename T>
template <typename... Args>
typename s21_list<T>::Iterator s21_list<T>::insert_many(Iterator pos,
                                                        Args&&... args) {
  (void)std::initializer_list<int>{
      (void(insert(pos, std::forward<Args>(args))), 0)...};
  return pos;
}

// insert_many_back
template <typename T>
template <typename... Args>
void s21_list<T>::insert_many_back(Args&&... args) {
  (void)std::initializer_list<int>{
      (void(push_back(std::forward<Args>(args))), 0)...};
}

template <typename T>
template <typename... Args>
void s21_list<T>::insert_many_front(Args&&... args) {
  // Создаем временный массив для сохранения порядка
  std::array<T, sizeof...(Args)> temp_args{std::forward<Args>(args)...};

  // Вставляем элементы в обратном порядке
  for (auto it = temp_args.rbegin(); it != temp_args.rend(); ++it) {
    push_front(*it);
  }
}