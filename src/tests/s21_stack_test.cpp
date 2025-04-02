#include <gtest/gtest.h>

#include <stdexcept>

#include "../code/s21_containers.h"
TEST(s21_StackTest, DefaultConstructor) {
  s21::s21_stack<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(s21_StackTest, InitializerListConstructor) {
  s21::s21_stack<int> s = {1, 2, 3};
  EXPECT_EQ(s.size(), 3);
  EXPECT_EQ(s.top(), 3);
}

TEST(s21_StackTest, CopyConstructor) {
  s21::s21_stack<int> s1 = {1, 2, 3};
  s21::s21_stack<int> s2(s1);
  EXPECT_EQ(s1.size(), s2.size());
  EXPECT_EQ(s1.top(), s2.top());
}

TEST(s21_StackTest, MoveConstructor) {
  s21::s21_stack<int> s1 = {1, 2, 3};
  s21::s21_stack<int> s2(std::move(s1));
  EXPECT_EQ(s2.size(), 3);
  EXPECT_TRUE(s1.empty());
}

TEST(s21_StackTest, PushPop) {
  s21::s21_stack<int> s;
  s.push(42);
  EXPECT_EQ(s.top(), 42);
  s.pop();
  EXPECT_TRUE(s.empty());
}

TEST(s21_StackTest, Swap) {
  s21::s21_stack<int> s1 = {1, 2, 3};
  s21::s21_stack<int> s2 = {4, 5};
  s1.swap(s2);
  EXPECT_EQ(s1.size(), 2);
  EXPECT_EQ(s2.size(), 3);
}

TEST(s21_StackTest, EmptyStackTop) {
  s21::s21_stack<int> s;
  EXPECT_THROW(s.top(), std::out_of_range);
}

TEST(s21_StackTest, EmptyStackPop) {
  s21::s21_stack<int> s;
  EXPECT_THROW(s.pop(), std::out_of_range);
}

TEST(s21_StackTest, InsertManyBack) {
  s21::s21_stack<int> s;

  // Вставка нескольких элементов
  s.insert_many_back(1, 2, 3);
  EXPECT_EQ(s.size(), 3);
  EXPECT_EQ(s.top(), 3);  // Последний добавленный элемент на вершине

  s.pop();
  EXPECT_EQ(s.top(), 2);

  // Вставка в непустой стек
  s.insert_many_back(4, 5);
  EXPECT_EQ(s.size(), 4);
  EXPECT_EQ(s.top(), 5);

  // Вставка без аргументов
  EXPECT_NO_THROW(s.insert_many_back());
  EXPECT_EQ(s.size(), 4);  // Размер не изменился
}

TEST(s21_StackTest, InsertManyBackDifferentTypes) {
  s21::s21_stack<int> s;

  // Проверка работы с разными типами (если они конвертируются в T)
  s.insert_many_back(1, 2.5, 'a');  // 2.5 и 'a' будут преобразованы в int
  EXPECT_EQ(s.size(), 3);
  EXPECT_EQ(s.top(), 97);  // ASCII код 'a'
}