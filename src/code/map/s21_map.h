#pragma once
#include <cstddef>
#include <utility>

#include "../vector/s21_vector.h"

namespace s21 {

enum RBTreeColor { RED, BLACK };
// Узел дерева
template <typename Key, typename Value>
class RBNode {
 public:
  Key key;
  Value value;
  RBTreeColor color;
  RBNode* left;
  RBNode* right;
  RBNode* parent;

  RBNode(const Key& k, const Value& v, RBTreeColor c = RED)
      : key(k),
        value(v),
        color(c),
        left(nullptr),
        right(nullptr),
        parent(nullptr) {}
};

// Карта на основе красно-черного дерева
template <typename Key, typename Value>
class s21_map {
 private:
  RBNode<Key, Value>* root;
  RBNode<Key, Value>* nil;
  size_t size_;

  void insertFixup(RBNode<Key, Value>* node);
  void leftRotate(RBNode<Key, Value>* x);
  void rightRotate(RBNode<Key, Value>* y);
  void clearHelper(RBNode<Key, Value>* node);

 public:
  using value_type = std::pair<const Key, Value>;

  class iterator;
  class const_iterator;

  s21_map() : size_(0) {
    nil = new RBNode<Key, Value>(Key(), Value(), BLACK);
    nil->left = nil;
    nil->right = nil;
    nil->parent = nil;
    root = nil;
  }
  s21_map(std::initializer_list<value_type> const& items);
  s21_map(const s21_map& m);
  s21_map(s21_map&& m) noexcept;
  s21_map<Key, Value>& operator=(s21_map&& m) noexcept;
  s21_map<Key, Value>& operator=(const s21_map& other);

  ~s21_map() {
    clear();
    delete nil;
  }

  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;
  const_iterator cbegin() const;
  const_iterator cend() const;

  Value& operator[](const Key& key);
  Value& at(const Key& key);
  const Value& at(const Key& key) const;
  bool contains(const Key& key) const;

  iterator find(const Key& key);
  std::pair<iterator, bool> insert(const value_type& value);
  std::pair<iterator, bool> insert(const Key& key, const Value& obj);
  std::pair<iterator, bool> insert_or_assign(const Key& key, const Value& obj);

  void erase(iterator pos);
  void transplant(RBNode<Key, Value>* u, RBNode<Key, Value>* v);
  RBNode<Key, Value>* minimum(RBNode<Key, Value>* node);
  void eraseFixup(RBNode<Key, Value>* node);

  void swap(s21_map& other);

  size_t size();
  bool empty();
  void clear();

  template <typename... Args>
  s21_vector<std::pair<iterator, bool>> insert_many(Args&&... args);
};

}  // namespace s21

#include "s21_map.tpp"