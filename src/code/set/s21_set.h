#pragma once
#include <initializer_list>
#include <utility>

#include "../vector/s21_vector.h"

namespace s21 {

template <typename Key>
class s21_set {
  struct Node {
    Key key;
    Node* left;
    Node* right;
    Node* parent;

    explicit Node(const Key& k)
        : key(k), left(nullptr), right(nullptr), parent(nullptr) {}
  };

  Node* root;
  size_t size_;

 public:
  using value_type = Key;

  class iterator {
    Node* node_;
    friend class s21_set<Key>;

   public:
    explicit iterator(Node* node = nullptr) : node_(node) {}
    value_type& operator*() const { return node_->key; }
    iterator& operator++();
    iterator& operator--();
    bool operator==(const iterator& other) const {
      return node_ == other.node_;
    }
    bool operator!=(const iterator& other) const { return !(*this == other); }
  };

  class const_iterator {
    Node* node_;
    friend class s21_set<Key>;

   public:
    explicit const_iterator(Node* node = nullptr) : node_(node) {}
    const value_type& operator*() const { return node_->key; }
    const_iterator& operator++();
    bool operator==(const const_iterator& other) const {
      return node_ == other.node_;
    }
    bool operator!=(const const_iterator& other) const {
      return !(*this == other);
    }
  };

  s21_set();
  s21_set(std::initializer_list<value_type> const& items);
  s21_set(const s21_set& s);
  s21_set(s21_set&& s) noexcept;
  ~s21_set();

  s21_set& operator=(s21_set&& s) noexcept;

  iterator begin();
  iterator end();
  const_iterator begin() const;
  const_iterator end() const;

  bool empty() const;
  size_t size() const;

  template <typename... Args>
  s21_vector<std::pair<iterator, bool>> insert_many(Args&&... args);

  void clear();
  std::pair<iterator, bool> insert(const value_type& value);
  void erase(iterator pos);
  void swap(s21_set& other);

  iterator find(const Key& key);
  bool contains(const Key& key) const;

 private:
  Node* copy_tree(Node* node, Node* parent);
  void destroy_tree(Node* node);
  Node* find_node(const Key& key) const;
  Node* minimum(Node* node) const;
  Node* maximum(Node* node) const;
};
}  // namespace s21

#include "s21_set.tpp"