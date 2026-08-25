#pragma once
#include "s21_set.h"
using namespace s21;

template <typename Key>
typename s21_set<Key>::iterator& s21_set<Key>::iterator::operator++() {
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
typename s21_set<Key>::iterator& s21_set<Key>::iterator::operator--() {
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
typename s21_set<Key>::const_iterator&
s21_set<Key>::const_iterator::operator++() {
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
s21_set<Key>::s21_set() : root(nullptr), size_(0) {}

template <typename Key>
s21_set<Key>::s21_set(std::initializer_list<value_type> const& items)
    : s21_set() {
  for (const auto& item : items) {
    insert(item);
  }
}

template <typename Key>
s21_set<Key>::s21_set(const s21_set& s)
    : root(copy_tree(s.root, nullptr)), size_(s.size_) {}

template <typename Key>
s21_set<Key>::s21_set(s21_set&& s) noexcept : root(s.root), size_(s.size_) {
  s.root = nullptr;
  s.size_ = 0;
}

template <typename Key>
s21_set<Key>::~s21_set() {
  clear();
}

template <typename Key>
s21_set<Key>& s21_set<Key>::operator=(s21_set&& s) noexcept {
  if (this != &s) {
    clear();
    root = s.root;
    size_ = s.size_;
    s.root = nullptr;
    s.size_ = 0;
  }
  return *this;
}

template <typename Key>
typename s21_set<Key>::iterator s21_set<Key>::begin() {
  return iterator(minimum(root));
}

template <typename Key>
typename s21_set<Key>::iterator s21_set<Key>::end() {
  return iterator(nullptr);
}

template <typename Key>
bool s21_set<Key>::empty() const {
  return size_ == 0;
}

template <typename Key>
size_t s21_set<Key>::size() const {
  return size_;
}

template <typename Key>
void s21_set<Key>::clear() {
  destroy_tree(root);
  root = nullptr;
  size_ = 0;
}

template <typename Key>
std::pair<typename s21_set<Key>::iterator, bool> s21_set<Key>::insert(
    const value_type& value) {
  Node* parent = nullptr;
  Node* current = root;

  while (current != nullptr) {
    parent = current;
    if (value < current->key) {
      current = current->left;
    } else if (current->key < value) {
      current = current->right;
    } else {
      return {iterator(current), false};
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
  return {iterator(new_node), true};
}

template <typename Key>
void s21_set<Key>::erase(iterator pos) {
  if (pos == end()) {
    throw std::out_of_range("Cannot erase end() iterator");
  }

  Node* node = pos.node_;
  if (!node) return;
  Node* to_delete = nullptr;
  Node* child = nullptr;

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
void s21_set<Key>::swap(s21_set& other) {
  std::swap(root, other.root);
  std::swap(size_, other.size_);
}

template <typename Key>
typename s21_set<Key>::iterator s21_set<Key>::find(const Key& key) {
  return iterator(find_node(key));
}

template <typename Key>
bool s21_set<Key>::contains(const Key& key) const {
  return find_node(key) != nullptr;
}

// Вспомогательные методы
template <typename Key>
typename s21_set<Key>::Node* s21_set<Key>::copy_tree(Node* node, Node* parent) {
  if (node == nullptr) return nullptr;

  Node* new_node = new Node(node->key);
  new_node->parent = parent;
  new_node->left = copy_tree(node->left, new_node);
  new_node->right = copy_tree(node->right, new_node);

  return new_node;
}

template <typename Key>
void s21_set<Key>::destroy_tree(Node* node) {
  if (node != nullptr) {
    destroy_tree(node->left);
    destroy_tree(node->right);
    delete node;
  }
}

template <typename Key>
typename s21_set<Key>::Node* s21_set<Key>::find_node(const Key& key) const {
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
typename s21_set<Key>::Node* s21_set<Key>::minimum(Node* node) const {
  if (node == nullptr) return nullptr;
  while (node->left != nullptr) {
    node = node->left;
  }
  return node;
}

template <typename Key>
typename s21_set<Key>::Node* s21_set<Key>::maximum(Node* node) const {
  if (node == nullptr) return nullptr;
  while (node->right != nullptr) {
    node = node->right;
  }
  return node;
}

template <typename Key>
template <typename... Args>
s21_vector<std::pair<typename s21_set<Key>::iterator, bool>>
s21_set<Key>::insert_many(Args&&... args) {
  s21_vector<std::pair<iterator, bool>> results;
  results.reserve(sizeof...(Args));
  (results.push_back(insert(std::forward<Args>(args))), ...);
  return results;
}