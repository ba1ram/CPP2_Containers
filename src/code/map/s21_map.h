#pragma once
#include <cstddef>
#include <utility>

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

  s21_map() : size_(0) {
    nil = new RBNode<Key, Value>(Key(), Value(), BLACK);
    nil->left = nil;
    nil->right = nil;
    nil->parent = nil;
    root = nil;
  }
  ~s21_map() {
    clear();
    delete nil;
  }

  iterator begin();
  iterator end();

  Value& operator[](const Key& key);

  iterator find(const Key& key);
  std::pair<iterator, bool> insert(const value_type& value);
  std::pair<iterator, bool> insert(const Key& key, const Value& obj);
  std::pair<iterator, bool> insert_or_assign(const Key& key, const Value& obj);

  size_t size();
  bool empty();
  void clear();
};

}  // namespace s21

#include "s21_map.tpp"