#pragma once
#include <cstddef>

namespace s21 {

// Узел дерева
template <typename Key, typename Value>
class RBNode {
 public:
  enum Color { RED, BLACK };

  Key key;
  Value value;
  Color color;
  RBNode* left;
  RBNode* right;
  RBNode* parent;

  RBNode(const Key& k, const Value& v, Color c = RED)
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
  size_t size();
};

}  // namespace s21

#include "s21_map.tpp"