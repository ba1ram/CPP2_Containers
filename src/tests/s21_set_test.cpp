#include <gtest/gtest.h>

#include <stdexcept>

#include "../code/s21_containers.h"

TEST(s21_SetTest, DefaultConstructor) {
  s21_set<int> s;
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(s21_SetTest, InitializerListConstructor) {
  s21_set<int> s = {1, 2, 3, 4};
  EXPECT_EQ(s.size(), 4);
  EXPECT_TRUE(s.contains(1));
  EXPECT_TRUE(s.contains(2));
  EXPECT_TRUE(s.contains(3));
  EXPECT_TRUE(s.contains(4));
}

TEST(s21_SetTest, CopyConstructor) {
  s21_set<int> s1 = {1, 2, 3};
  s21_set<int> s2(s1);
  EXPECT_EQ(s1.size(), s2.size());
  EXPECT_TRUE(s2.contains(1));
  EXPECT_TRUE(s2.contains(2));
  EXPECT_TRUE(s2.contains(3));
}

TEST(s21_SetTest, MoveConstructor) {
  s21_set<int> s1 = {1, 2, 3};
  s21_set<int> s2(std::move(s1));
  EXPECT_EQ(s2.size(), 3);
  EXPECT_TRUE(s1.empty());
}

TEST(s21_SetTest, Insert) {
  s21_set<int> s;
  auto res = s.insert(1);
  EXPECT_TRUE(res.second);
  EXPECT_EQ(*res.first, 1);
  EXPECT_EQ(s.size(), 1);

  auto res2 = s.insert(1);
  EXPECT_FALSE(res2.second);
}

TEST(s21_SetTest, Erase) {
  s21_set<int> s = {1, 2, 3};
  auto it = s.find(2);
  s.erase(it);
  EXPECT_EQ(s.size(), 2);
  EXPECT_FALSE(s.contains(2));
}

TEST(s21_SetTest, Find) {
  s21_set<int> s = {1, 2, 3};
  auto it = s.find(2);
  EXPECT_NE(it, s.end());
  EXPECT_EQ(*it, 2);

  it = s.find(5);
  EXPECT_EQ(it, s.end());
}

TEST(s21_SetTest, Contains) {
  s21_set<int> s = {1, 2, 3};
  EXPECT_TRUE(s.contains(1));
  EXPECT_FALSE(s.contains(5));
}

TEST(s21_SetTest, Swap) {
  s21_set<int> s1 = {1, 2, 3};
  s21_set<int> s2 = {4, 5};
  s1.swap(s2);
  EXPECT_EQ(s1.size(), 2);
  EXPECT_EQ(s2.size(), 3);
  EXPECT_TRUE(s1.contains(4));
  EXPECT_TRUE(s2.contains(1));
}

TEST(s21_SetTest, Clear) {
  s21_set<int> s = {1, 2, 3};
  s.clear();
  EXPECT_TRUE(s.empty());
  EXPECT_EQ(s.size(), 0);
}

TEST(s21_SetTest, EraseFullCoverage) {
  s21::s21_set<int> s = {50, 30, 70, 20, 40, 60, 80};

  // 1. Удаление листа (нет потомков)
  auto it = s.find(20);
  s.erase(it);
  EXPECT_FALSE(s.contains(20));

  // 2. Удаление с одним правым потомком
  it = s.find(30);
  s.erase(it);
  EXPECT_FALSE(s.contains(30));
  EXPECT_TRUE(s.contains(40));

  // 3. Удаление с одним левым потомком
  s.insert(25);  // добавляем левого потомка для 40
  it = s.find(40);
  s.erase(it);
  EXPECT_TRUE(s.contains(25));

  // 4. Удаление с двумя потомками
  it = s.find(50);  // корень
  s.erase(it);
  EXPECT_FALSE(s.contains(50));
  EXPECT_TRUE(s.contains(60));

  // 5. Попытка удаления end()
  EXPECT_THROW(s.erase(s.end()), std::out_of_range);
}

TEST(s21_SetTest, TreeOperations) {
  s21::s21_set<int> s1 = {10, 5, 15, 3, 7, 12, 18};

  // Проверка копирования
  s21::s21_set<int> s2(s1);
  EXPECT_EQ(s1.size(), s2.size());

  // Проверка очистки
  s2.clear();
  EXPECT_TRUE(s2.empty());
  EXPECT_EQ(s2.begin(), s2.end());
}