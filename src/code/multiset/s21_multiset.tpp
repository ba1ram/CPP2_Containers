#include <algorithm>
#include <stdexcept>

#include "s21_multiset.h"

namespace s21 {

template <typename Key>
typename s21_multiset<Key>::iterator&
s21_multiset<Key>::iterator::operator++() {
  if (node_->right != nullptr) {
    node_ = node_->right;
    while (node_->left != nullptr) {
      node_ = node_->left;
    }
  } else {
    Node* parent = node_->parent;
    while (parent != nullptr && node_ == parent->right) {
      node_ = parent;
      parent = parent->parent;
    }
    node_ = parent;
  }
  return *this;
}

template <typename Key>
typename s21_multiset<Key>::iterator&
s21_multiset<Key>::iterator::operator--() {
  if (node_ == nullptr) {
    // Для end() - возвращаем максимальный элемент
    node_ = maximum(root);
  } else if (node_->left != nullptr) {
    // Если есть левое поддерево - идем вправо до конца
    node_ = maximum(node_->left);
  } else {
    // Идем вверх по родителям
    Node* parent = node_->parent;
    while (parent != nullptr && node_ == parent->left) {
      node_ = parent;
      parent = parent->parent;
    }
    node_ = parent;
  }
  return *this;
}

template <typename Key>
typename s21_multiset<Key>::const_iterator&
s21_multiset<Key>::const_iterator::operator++() {
  if (node_->right != nullptr) {
    node_ = node_->right;
    while (node_->left != nullptr) {
      node_ = node_->left;
    }
  } else {
    Node* parent = node_->parent;
    while (parent != nullptr && node_ == parent->right) {
      node_ = parent;
      parent = parent->parent;
    }
    node_ = parent;
  }
  return *this;
}

template <typename Key>
s21_multiset<Key>::s21_multiset() : root(nullptr), size_(0) {}

template <typename Key>
s21_multiset<Key>::s21_multiset(std::initializer_list<value_type> const& items)
    : s21_multiset() {
  for (const auto& item : items) {
    insert(item);
  }
}

template <typename Key>
s21_multiset<Key>::s21_multiset(const s21_multiset& ms)
    : root(copy_tree(ms.root, nullptr)), size_(ms.size_) {}

template <typename Key>
s21_multiset<Key>::s21_multiset(s21_multiset&& ms) noexcept
    : root(ms.root), size_(ms.size_) {
  ms.root = nullptr;
  ms.size_ = 0;
}

template <typename Key>
s21_multiset<Key>::~s21_multiset() {
  clear();
}

template <typename Key>
s21_multiset<Key>& s21_multiset<Key>::operator=(s21_multiset&& ms) noexcept {
  if (this != &ms) {
    clear();
    root = ms.root;
    size_ = ms.size_;
    ms.root = nullptr;
    ms.size_ = 0;
  }
  return *this;
}

template <typename Key>
typename s21_multiset<Key>::iterator s21_multiset<Key>::begin() noexcept {
  return iterator(minimum(root));
}

template <typename Key>
typename s21_multiset<Key>::iterator s21_multiset<Key>::end() noexcept {
  return iterator(nullptr);
}

template <typename Key>
typename s21_multiset<Key>::const_iterator s21_multiset<Key>::begin()
    const noexcept {
  return const_iterator(minimum(root), this);
}

template <typename Key>
typename s21_multiset<Key>::const_iterator s21_multiset<Key>::end()
    const noexcept {
  return const_iterator(nullptr, this);
}

template <typename Key>
bool s21_multiset<Key>::empty() const noexcept {
  return size_ == 0;
}

template <typename Key>
size_t s21_multiset<Key>::size() const noexcept {
  return size_;
}

template <typename Key>
size_t s21_multiset<Key>::max_size() const noexcept {
  return std::numeric_limits<size_t>::max() / sizeof(Node) / 2;
}

template <typename Key>
void s21_multiset<Key>::clear() noexcept {
  destroy_tree(root);
  root = nullptr;
  size_ = 0;
}

template <typename Key>
typename s21_multiset<Key>::iterator s21_multiset<Key>::insert(
    const value_type& value) {
  Node* parent = nullptr;
  Node* current = root;

  while (current != nullptr) {
    parent = current;
    if (value < current->key) {
      current = current->left;
    } else {
      current = current->right;
    }
  }

  Node* new_node = new Node(value);
  new_node->parent = parent;

  if (parent == nullptr) {
    root = new_node;
  } else if (value < parent->key) {
    parent->left = new_node;
  } else {
    parent->right = new_node;
  }

  size_++;
  return iterator(new_node);
}

template <typename Key>
void s21_multiset<Key>::erase(iterator pos) {
  if (pos == end()) return;

  Node* node = pos.node_;
  Node* to_delete = nullptr;
  Node* child = nullptr;

  // Standard BST delete logic
  if (node->left == nullptr || node->right == nullptr) {
    to_delete = node;
  } else {
    to_delete = minimum(node->right);
  }

  if (to_delete->left != nullptr) {
    child = to_delete->left;
  } else {
    child = to_delete->right;
  }

  if (child != nullptr) {
    child->parent = to_delete->parent;
  }

  if (to_delete->parent == nullptr) {
    root = child;
  } else if (to_delete == to_delete->parent->left) {
    to_delete->parent->left = child;
  } else {
    to_delete->parent->right = child;
  }

  if (to_delete != node) {
    node->key = to_delete->key;
  }

  delete to_delete;
  size_--;
}

template <typename Key>
void s21_multiset<Key>::swap(s21_multiset& other) noexcept {
  std::swap(root, other.root);
  std::swap(size_, other.size_);
}

template <typename Key>
size_t s21_multiset<Key>::count(const Key& key) const {
  size_t cnt = 0;
  Node* current = root;
  while (current != nullptr) {
    if (key < current->key) {
      current = current->left;
    } else if (current->key < key) {
      current = current->right;
    } else {
      cnt++;
      current = current->right;
    }
  }
  return cnt;
}

template <typename Key>
typename s21_multiset<Key>::iterator s21_multiset<Key>::find(const Key& key) {
  Node* current = root;
  while (current != nullptr) {
    if (key < current->key) {
      current = current->left;
    } else if (current->key < key) {
      current = current->right;
    } else {
      return iterator(current);
    }
  }
  return end();
}

template <typename Key>
bool s21_multiset<Key>::contains(const Key& key) const {
  return find_node(key) != nullptr;
}

template <typename Key>
std::pair<typename s21_multiset<Key>::iterator,
          typename s21_multiset<Key>::iterator>
s21_multiset<Key>::equal_range(const Key& key) {
  return {lower_bound(key), upper_bound(key)};
}

template <typename Key>
typename s21_multiset<Key>::iterator s21_multiset<Key>::lower_bound(
    const Key& key) {
  Node* current = root;
  Node* result = nullptr;
  while (current != nullptr) {
    if (!(current->key < key)) {
      result = current;
      current = current->left;
    } else {
      current = current->right;
    }
  }
  return result ? iterator(result) : end();
}

template <typename Key>
typename s21_multiset<Key>::iterator s21_multiset<Key>::upper_bound(
    const Key& key) {
  Node* current = root;
  Node* result = nullptr;
  while (current != nullptr) {
    if (key < current->key) {
      result = current;
      current = current->left;
    } else {
      current = current->right;
    }
  }
  return result ? iterator(result) : end();
}

template <typename Key>
template <typename... Args>
s21::s21_vector<std::pair<typename s21_multiset<Key>::iterator, bool>>
s21_multiset<Key>::insert_many(Args&&... args) {
  s21::s21_vector<std::pair<iterator, bool>> results;
  (results.push_back(std::make_pair(insert(std::forward<Args>(args)), true)),
   ...);
  return results;
}

// Вспомогательные методы
template <typename Key>
typename s21_multiset<Key>::Node* s21_multiset<Key>::copy_tree(Node* node,
                                                               Node* parent) {
  if (!node) return nullptr;

  Node* new_node = new Node(node->key);
  new_node->parent = parent;
  new_node->left = copy_tree(node->left, new_node);
  new_node->right = copy_tree(node->right, new_node);

  return new_node;
}

template <typename Key>
void s21_multiset<Key>::destroy_tree(Node* node) {
  if (node) {
    destroy_tree(node->left);
    destroy_tree(node->right);
    delete node;
  }
}

template <typename Key>
typename s21_multiset<Key>::Node* s21_multiset<Key>::find_node(
    const Key& key) const {
  Node* current = root;
  while (current != nullptr) {
    if (key < current->key) {
      current = current->left;
    } else if (current->key < key) {
      current = current->right;
    } else {
      return current;
    }
  }
  return nullptr;
}

template <typename Key>
typename s21_multiset<Key>::Node* s21_multiset<Key>::minimum(Node* node) const {
  while (node && node->left) {
    node = node->left;
  }
  return node;
}

template <typename Key>
typename s21_multiset<Key>::Node* s21_multiset<Key>::maximum(Node* node) const {
  while (node && node->right) {
    node = node->right;
  }
  return node;
}

}  // namespace s21