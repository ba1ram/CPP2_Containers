#include "s21_map.h"
using namespace s21;

template <typename Key, typename Value>
class s21_map<Key, Value>::iterator {
  RBNode<Key, Value>* current;
  const s21_map<Key, Value>* map;

 public:
  // Конструкторы
  iterator() : current(nullptr), map(nullptr) {}
  iterator(RBNode<Key, Value>* node, const s21_map<Key, Value>* m)
      : current(node), map(m) {}

  // Оператор разыменования
  value_type& operator*() const {
    if (current == nullptr || current == map->nil) {
      throw std::out_of_range("Dereferencing invalid iterator");
    }
    // Создаем временную пару с неконстантным ключом для возврата
    static std::pair<Key, Value> temp;
    temp.first = current->key;
    temp.second = current->value;
    return reinterpret_cast<value_type&>(temp);
  }

  // Оператор доступа к члену
  value_type* operator->() const { return &(operator*()); }

  // Остальные методы итератора...
  iterator& operator++() {
    // Реализация инкремента
    return *this;
  }

  bool operator==(const iterator& other) const {
    return current == other.current;
  }

  bool operator!=(const iterator& other) const { return !(*this == other); }
};

template <typename Key, typename Value>
typename s21_map<Key, Value>::iterator s21_map<Key, Value>::begin() {
  if (root == nil) {
    return end();
  }

  RBNode<Key, Value>* node = root;
  while (node->left != nil) {
    node = node->left;
  }
  return iterator(node, this);
}

template <typename Key, typename Value>
typename s21_map<Key, Value>::iterator s21_map<Key, Value>::end() {
  return iterator(nil, this);
}

template <typename Key, typename Value>
Value& s21_map<Key, Value>::operator[](const Key& key) {
  // Пытаемся найти элемент
  auto it = find(key);

  // Если элемент не найден, вставляем новый с дефолтным значением
  if (it == end()) {
    auto result = insert(key, Value());  // Value() - значение по умолчанию
    it = result.first;
  }

  // Возвращаем ссылку на значение
  return it->second;
}

template <typename Key, typename Value>
typename s21_map<Key, Value>::iterator s21_map<Key, Value>::find(
    const Key& key) {
  RBNode<Key, Value>* current = root;

  while (current != nil) {
    if (key < current->key) {
      current = current->left;
    } else if (key > current->key) {
      current = current->right;
    } else {
      return iterator(current, this);  // Найден
    }
  }

  return end();  // Не найден
}

template <typename Key, typename Value>
size_t s21_map<Key, Value>::size() {
  return this->size_;
}

template <typename Key, typename Value>
bool s21_map<Key, Value>::empty() {
  return this->size_ == 0;
}

template <typename Key, typename Value>
void s21_map<Key, Value>::clear() {
  // Рекурсивная функция для удаления узлов
  clearHelper(root);

  // Сбрасываем корень и размер
  root = nil;
  size_ = 0;
}

template <typename Key, typename Value>
void s21_map<Key, Value>::clearHelper(RBNode<Key, Value>* node) {
  if (node != nil) {
    // Рекурсивно удаляем левое и правое поддеревья
    clearHelper(node->left);
    clearHelper(node->right);

    // Удаляем текущий узел
    delete node;
  }
}

template <typename Key, typename Value>
std::pair<typename s21_map<Key, Value>::iterator, bool>
s21_map<Key, Value>::insert(const value_type& value) {
  RBNode<Key, Value>* parent = nil;
  RBNode<Key, Value>* current = root;
  bool is_left_child = false;

  while (current != nil) {
    parent = current;
    if (value.first < current->key) {
      current = current->left;
      is_left_child = true;
    } else if (value.first > current->key) {
      current = current->right;
      is_left_child = false;
    } else {
      // Ключ уже существует
      return {iterator(current, this), false};
    }
  }
  RBNode<Key, Value>* new_node =
      new RBNode<Key, Value>(value.first, value.second, RED);
  new_node->parent = parent;
  new_node->left = nil;
  new_node->right = nil;

  // Присоединение к дереву
  if (parent == nil) {
    root = new_node;
  } else if (is_left_child) {
    parent->left = new_node;
  } else {
    parent->right = new_node;
  }

  // Балансировка и увеличение размера
  insertFixup(new_node);
  size_++;

  return {iterator(new_node, this), true};
}

template <typename Key, typename Value>
std::pair<typename s21_map<Key, Value>::iterator, bool>
s21_map<Key, Value>::insert(const Key& key, const Value& obj) {
  RBNode<Key, Value>* parent = nil;
  RBNode<Key, Value>* current = root;
  bool is_left_child = false;

  // Поиск места для вставки
  while (current != nil) {
    parent = current;
    if (key < current->key) {
      current = current->left;
      is_left_child = true;
    } else if (key > current->key) {
      current = current->right;
      is_left_child = false;
    } else {
      // Ключ уже существует
      return std::make_pair(iterator(current, this), false);
    }
  }

  // Создание нового узла
  RBNode<Key, Value>* new_node = new RBNode<Key, Value>(key, obj, RED);
  new_node->parent = parent;
  new_node->left = nil;
  new_node->right = nil;

  // Присоединение к дереву
  if (parent == nil) {
    root = new_node;  // Дерево было пустым
  } else if (is_left_child) {
    parent->left = new_node;
  } else {
    parent->right = new_node;
  }

  // Балансировка
  insertFixup(new_node);
  size_++;

  return std::make_pair(iterator(new_node, this), true);
}

template <typename Key, typename Value>
std::pair<typename s21_map<Key, Value>::iterator, bool>
s21_map<Key, Value>::insert_or_assign(const Key& key, const Value& obj) {
  RBNode<Key, Value>* parent = nil;
  RBNode<Key, Value>* current = root;
  bool is_left_child = false;

  // Поиск узла с заданным ключом
  while (current != nil) {
    parent = current;
    if (key < current->key) {
      current = current->left;
      is_left_child = true;
    } else if (key > current->key) {
      current = current->right;
      is_left_child = false;
    } else {
      // Ключ найден - обновляем значение
      current->value = obj;  // Вот критически важная строка!
      return std::make_pair(iterator(current, this), false);
    }
  }

  // Ключ не найден - вставляем новый узел
  RBNode<Key, Value>* new_node = new RBNode<Key, Value>(key, obj, RED);
  new_node->parent = parent;
  new_node->left = nil;
  new_node->right = nil;

  if (parent == nil) {
    root = new_node;
  } else if (is_left_child) {
    parent->left = new_node;
  } else {
    parent->right = new_node;
  }

  insertFixup(new_node);
  size_++;

  return std::make_pair(iterator(new_node, this), true);
}

template <typename Key, typename Value>
void s21_map<Key, Value>::insertFixup(RBNode<Key, Value>* node) {
  while (node != root && node->parent->color == RED) {
    if (node->parent == node->parent->parent->left) {
      // Случай 1: родитель - левый потомок деда
      RBNode<Key, Value>* uncle = node->parent->parent->right;

      if (uncle->color == RED) {
        // Случай 1.1: дядя красный - просто перекрашиваем
        node->parent->color = BLACK;
        uncle->color = BLACK;
        node->parent->parent->color = RED;
        node = node->parent->parent;
      } else {
        if (node == node->parent->right) {
          // Случай 1.2: дядя черный, узел - правый потомок - делаем левый
          // поворот
          node = node->parent;
          leftRotate(node);
        }
        // Случай 1.3: дядя черный, узел - левый потомок - перекрашиваем и
        // делаем правый поворот
        node->parent->color = BLACK;
        node->parent->parent->color = RED;
        rightRotate(node->parent->parent);
      }
    } else {
      // Симметричный случай: родитель - правый потомок деда
      RBNode<Key, Value>* uncle = node->parent->parent->left;

      if (uncle->color == RED) {
        // Случай 2.1: дядя красный
        node->parent->color = BLACK;
        uncle->color = BLACK;
        node->parent->parent->color = RED;
        node = node->parent->parent;
      } else {
        if (node == node->parent->left) {
          // Случай 2.2: дядя черный, узел - левый потомок
          node = node->parent;
          rightRotate(node);
        }
        // Случай 2.3: дядя черный, узел - правый потомок
        node->parent->color = BLACK;
        node->parent->parent->color = RED;
        leftRotate(node->parent->parent);
      }
    }
  }
  // Корень всегда должен быть черным
  root->color = BLACK;
}

template <typename Key, typename Value>
void s21_map<Key, Value>::leftRotate(RBNode<Key, Value>* x) {
  RBNode<Key, Value>* y = x->right;
  x->right = y->left;

  if (y->left != nil) {
    y->left->parent = x;
  }

  y->parent = x->parent;

  if (x->parent == nil) {
    root = y;
  } else if (x == x->parent->left) {
    x->parent->left = y;
  } else {
    x->parent->right = y;
  }

  y->left = x;
  x->parent = y;
}

template <typename Key, typename Value>
void s21_map<Key, Value>::rightRotate(RBNode<Key, Value>* y) {
  RBNode<Key, Value>* x = y->left;
  y->left = x->right;

  if (x->right != nil) {
    x->right->parent = y;
  }

  x->parent = y->parent;

  if (y->parent == nil) {
    root = x;
  } else if (y == y->parent->right) {
    y->parent->right = x;
  } else {
    y->parent->left = x;
  }

  x->right = y;
  y->parent = x;
}