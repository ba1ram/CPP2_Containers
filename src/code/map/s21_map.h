#pragma once
#include <cstddef>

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

 public:
  s21_map() : size_(0) {
    nil = new RBNode<Key, Value>(Key(), Value(), BLACK);
    nil->left = nil;
    nil->right = nil;
    nil->parent = nil;
    root = nil;
  }
  ~s21_map() {
    delete nil;  // Освобождаем память, выделенную для nil-узла
  }
  size_t size();
};

}  // namespace s21

#include "s21_map.tpp"