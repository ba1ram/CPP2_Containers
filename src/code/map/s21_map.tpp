#include "s21_map.h"
using namespace s21;

template <typename Key, typename Value>
class s21_map<Key, Value>::const_iterator {
  const RBNode<Key, Value>* current;
  const s21_map<Key, Value>* map;

 public:
  const_iterator() : current(nullptr), map(nullptr) {}
  const_iterator(const RBNode<Key, Value>* node, const s21_map<Key, Value>* m)
      : current(node), map(m) {}

  const value_type& operator*() const {
    if (current == nullptr || current == map->nil) {
      throw std::out_of_range("Dereferencing invalid iterator");
    }
    // Создаем временную пару с немодифицируемым ключом
    static std::pair<const Key, Value> temp;
    const_cast<Key&>(temp.first) =
        current->key;  // Безопасно, так как temp - временный объект
    temp.second = current->value;
    return temp;
  }

  const value_type* operator->() const { return &(operator*()); }
  const_iterator& operator++() {
    if (current == map->nil) return *this;

    if (current->right != map->nil) {
      current = current->right;
      while (current->left != map->nil) {
        current = current->left;
      }
    } else {
      const RBNode<Key, Value>* parent = current->parent;
      while (parent != map->nil && current == parent->right) {
        current = parent;
        parent = parent->parent;
      }
      current = parent;
    }
    return *this;
  }

  const_iterator operator++(int) {
    const_iterator tmp = *this;
    ++(*this);
    return tmp;
  }

  bool operator==(const const_iterator& other) const {
    return current == other.current;
  }

  bool operator!=(const const_iterator& other) const {
    return !(*this == other);
  }
};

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
  RBNode<Key, Value>* get_node() const { return current; }
  // Оператор доступа к члену
  value_type* operator->() const { return &(operator*()); }

  // Остальные методы итератора...
  iterator& operator++() {
    if (current == map->nil) return *this;

    if (current->right != map->nil) {
      // Если есть правое поддерево - идём к минимальному элементу в нём
      current = current->right;
      while (current->left != map->nil) {
        current = current->left;
      }
    } else {
      // Иначе идём вверх до первого правого поворота
      RBNode<Key, Value>* parent = current->parent;
      while (parent != map->nil && current == parent->right) {
        current = parent;
        parent = parent->parent;
      }
      current = parent;
    }
    return *this;
  }

  bool operator==(const iterator& other) const {
    return current == other.current;
  }

  bool operator!=(const iterator& other) const { return !(*this == other); }
};

template <typename Key, typename Value>
s21_map<Key, Value>::s21_map(std::initializer_list<value_type> const& items)
    : s21_map() {  // Делегируем конструктору по умолчанию
  for (const auto& item : items) {
    insert(item.first, item.second);
  }
}
template <typename Key, typename Value>
s21_map<Key, Value>::s21_map(const s21_map& other) : s21_map() {
  for (auto it = other.cbegin(); it != other.cend(); ++it) {
    insert(it->first, it->second);
  }
}
template <typename Key, typename Value>
s21_map<Key, Value>::s21_map(s21_map&& other) noexcept
    : root(other.root),
      nil(other.nil),  // Используем существующий nil из other
      size_(other.size_) {
  // Приводим other в валидное пустое состояние
  other.root = other.nil;
  other.size_ = 0;
  // Не трогаем other.nil - он теперь принадлежит новому объекту
}
template <typename Key, typename Value>
s21_map<Key, Value>& s21_map<Key, Value>::operator=(s21_map&& other) noexcept {
  if (this != &other) {
    // Очищаем текущее содержимое
    clear();
    delete nil;  // Удаляем старый nil

    // Перемещаем данные из other
    root = other.root;
    nil = other.nil;
    size_ = other.size_;

    // Создаем новый nil для other
    other.nil = new RBNode<Key, Value>(Key(), Value(), BLACK);
    other.nil->left = other.nil->right = other.nil->parent = other.nil;
    other.root = other.nil;
    other.size_ = 0;
  }
  return *this;
}

template <typename Key, typename Value>
s21_map<Key, Value>& s21_map<Key, Value>::operator=(const s21_map& other) {
  if (this != &other) {
    // Создаем временную копию
    s21_map temp(other);

    // Обмениваем содержимое с текущим объектом
    swap(temp);

    // temp уничтожается здесь, освобождая старые данные
  }
  return *this;
}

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
typename s21_map<Key, Value>::const_iterator s21_map<Key, Value>::begin()
    const {
  if (root == nil) {
    return end();
  }

  const RBNode<Key, Value>* node = root;
  while (node->left != nil) {
    node = node->left;
  }
  return const_iterator(node, this);
}

template <typename Key, typename Value>
typename s21_map<Key, Value>::const_iterator s21_map<Key, Value>::end() const {
  return const_iterator(nil, this);
}

template <typename Key, typename Value>
typename s21_map<Key, Value>::const_iterator s21_map<Key, Value>::cbegin()
    const {
  return begin();
}

template <typename Key, typename Value>
typename s21_map<Key, Value>::const_iterator s21_map<Key, Value>::cend() const {
  return end();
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
Value& s21_map<Key, Value>::at(const Key& key) {
  RBNode<Key, Value>* node = root;
  while (node != nil) {
    if (key < node->key) {
      node = node->left;
    } else if (key > node->key) {
      node = node->right;
    } else {
      return node->value;
    }
  }
  throw std::out_of_range("Key not found in map");
}
template <typename Key, typename Value>
const Value& s21_map<Key, Value>::at(const Key& key) const {
  RBNode<Key, Value>* node = root;
  while (node != nil) {
    if (key < node->key) {
      node = node->left;
    } else if (key > node->key) {
      node = node->right;
    } else {
      return node->value;
    }
  }
  throw std::out_of_range("Key not found in map");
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
  while (root != nil) {
    erase(begin());
  }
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

template <typename Key, typename Value>
void s21_map<Key, Value>::erase(iterator pos) {
  if (pos == end() || pos.get_node() == nullptr) {
    return;
  }

  RBNode<Key, Value>* z = pos.get_node();
  RBNode<Key, Value>* y = z;
  RBNode<Key, Value>* x = nullptr;
  RBTreeColor y_original_color = y->color;

  if (z->left == nil) {
    x = z->right;
    transplant(z, z->right);
  } else if (z->right == nil) {
    x = z->left;
    transplant(z, z->left);
  } else {
    y = minimum(z->right);
    y_original_color = y->color;
    x = y->right;

    if (y->parent == z) {
      if (x != nil) x->parent = y;
    } else {
      transplant(y, y->right);
      y->right = z->right;
      y->right->parent = y;
    }

    transplant(z, y);
    y->left = z->left;
    y->left->parent = y;
    y->color = z->color;
  }

  delete z;
  size_--;

  if (y_original_color == BLACK) {
    eraseFixup(x);
  }
}

template <typename Key, typename Value>
void s21_map<Key, Value>::transplant(RBNode<Key, Value>* u,
                                     RBNode<Key, Value>* v) {
  if (u->parent == nil) {
    root = v;
  } else if (u == u->parent->left) {
    u->parent->left = v;
  } else {
    u->parent->right = v;
  }
  v->parent = u->parent;
}

template <typename Key, typename Value>
RBNode<Key, Value>* s21_map<Key, Value>::minimum(RBNode<Key, Value>* node) {
  if (node == nil) return nil;
  while (node->left != nil) {
    node = node->left;
  }
  return node;
}

template <typename Key, typename Value>
void s21_map<Key, Value>::eraseFixup(RBNode<Key, Value>* node) {
  while (node != root && node->color == BLACK) {
    if (node == node->parent->left) {
      RBNode<Key, Value>* sibling = node->parent->right;

      // Случай 1: брат красный
      if (sibling->color == RED) {
        sibling->color = BLACK;
        node->parent->color = RED;
        leftRotate(node->parent);
        sibling = node->parent->right;
      }

      // Случай 2: оба ребенка брата черные
      if (sibling->left->color == BLACK && sibling->right->color == BLACK) {
        sibling->color = RED;
        node = node->parent;
      } else {
        // Случай 3: правый ребенок брата черный
        if (sibling->right->color == BLACK) {
          sibling->left->color = BLACK;
          sibling->color = RED;
          rightRotate(sibling);
          sibling = node->parent->right;
        }

        // Случай 4: правый ребенок брата красный
        sibling->color = node->parent->color;
        node->parent->color = BLACK;
        sibling->right->color = BLACK;
        leftRotate(node->parent);
        node = root;
      }
    } else {
      // Симметричный случай для правого поддерева
      RBNode<Key, Value>* sibling = node->parent->left;

      if (sibling->color == RED) {
        sibling->color = BLACK;
        node->parent->color = RED;
        rightRotate(node->parent);
        sibling = node->parent->left;
      }

      if (sibling->right->color == BLACK && sibling->left->color == BLACK) {
        sibling->color = RED;
        node = node->parent;
      } else {
        if (sibling->left->color == BLACK) {
          sibling->right->color = BLACK;
          sibling->color = RED;
          leftRotate(sibling);
          sibling = node->parent->left;
        }

        sibling->color = node->parent->color;
        node->parent->color = BLACK;
        sibling->left->color = BLACK;
        rightRotate(node->parent);
        node = root;
      }
    }
  }
  node->color = BLACK;
}

template <typename Key, typename Value>
bool s21_map<Key, Value>::contains(const Key& key) const {
  RBNode<Key, Value>* current = root;
  while (current != nil) {
    if (key < current->key) {
      current = current->left;
    } else if (key > current->key) {
      current = current->right;
    } else {
      return true;
    }
  }
  return false;
}

template <typename Key, typename Value>
void s21_map<Key, Value>::swap(s21_map& other) {
  // Обмениваем указатели на корни деревьев
  std::swap(root, other.root);

  // Обмениваем nil-узлы
  std::swap(nil, other.nil);

  // Обмениваем размеры
  std::swap(size_, other.size_);
}

// template <typename Key, typename Value>
// template <typename... Args>
// std::vector<std::pair<typename s21_map<Key, Value>::iterator, bool>>
// s21_map<Key, Value>::insert_many(Args&&... args) {
//     std::vector<std::pair<iterator, bool>> results;
//     (results.push_back(insert(std::forward<Args>(args))), ...);
//     return results;
// }