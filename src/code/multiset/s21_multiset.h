#pragma once
#include <initializer_list>
#include <vector>

#include "../vector/s21_vector.h"

namespace s21 {

template <typename Key>
class s21_multiset {
  struct Node {
    Key key;
    Node* left;
    Node* right;
    Node* parent;
    size_t count;  // Количество дубликатов

    explicit Node(const Key& k)
        : key(k), left(nullptr), right(nullptr), parent(nullptr), count(1) {}
  };

  Node* root;
  size_t size_;

 public:
  using key_type = Key;
  using value_type = Key;
  using size_type = size_t;
  class iterator {
    Node* node_;
    friend class s21_multiset<Key>;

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
    friend class s21_multiset<Key>;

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

  // Конструкторы
  s21_multiset();
  s21_multiset(std::initializer_list<value_type> const& items);
  s21_multiset(const s21_multiset& ms);
  s21_multiset(s21_multiset&& ms) noexcept;
  ~s21_multiset();

  s21_multiset& operator=(s21_multiset&& ms) noexcept;

  // Итераторы
  iterator begin() noexcept;
  iterator end() noexcept;
  const_iterator begin() const noexcept;
  const_iterator end() const noexcept;

  // Capacity
  bool empty() const noexcept;
  size_type size() const noexcept;
  size_type max_size() const noexcept;

  // Modifiers
  void clear() noexcept;
  iterator insert(const value_type& value);
  void erase(iterator pos);
  void swap(s21_multiset& other) noexcept;

  // Lookup
  size_type count(const Key& key) const;
  iterator find(const Key& key);
  bool contains(const Key& key) const;
  std::pair<iterator, iterator> equal_range(const Key& key);
  iterator lower_bound(const Key& key);
  iterator upper_bound(const Key& key);

  // Insertion
  template <typename... Args>
  s21::s21_vector<std::pair<iterator, bool>> insert_many(Args&&... args);

 private:
  // Вспомогательные методы
  Node* copy_tree(Node* node, Node* parent);
  void destroy_tree(Node* node);
  Node* find_node(const Key& key) const;
  Node* minimum(Node* node) const;
  Node* maximum(Node* node) const;
};

}  // namespace s21

#include "s21_multiset.tpp"