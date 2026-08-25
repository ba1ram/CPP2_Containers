#include <gtest/gtest.h>

#include <stdexcept>

#include "../code/s21_containers.h"

TEST(s21_VectorTest, DefaultConstructor) {
  s21::s21_vector<int> v;
  EXPECT_TRUE(v.empty());
  EXPECT_EQ(v.size(), 0);
  EXPECT_EQ(v.capacity(), 0);
}

TEST(s21_VectorTest, SizeConstructor) {
  s21::s21_vector<int> v(5);
  EXPECT_EQ(v.size(), 5);
  EXPECT_GE(v.capacity(), 5);
}

TEST(s21_VectorTest, InitializerListConstructor) {
  s21::s21_vector<int> v = {1, 2, 3};
  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v[0], 1);
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[2], 3);
}

TEST(s21_VectorTest, AtAndOperator) {
  s21::s21_vector<int> v = {10, 20, 30};
  EXPECT_EQ(v.at(1), 20);
  EXPECT_EQ(v[2], 30);
  EXPECT_THROW(v.at(3), std::out_of_range);
}

TEST(s21_VectorTest, InsertMany) {
  s21::s21_vector<int> v = {1, 2, 3};
  auto it = v.insert_many(v.begin() + 1, 4, 5, 6);
  EXPECT_EQ(v.size(), 6);
  EXPECT_EQ(*it, 4);
  EXPECT_EQ(v[1], 4);
  EXPECT_EQ(v[2], 5);
  EXPECT_EQ(v[3], 6);
}

TEST(s21_VectorTest, InsertManyBack) {
  s21::s21_vector<std::string> v;
  v.insert_many_back("hello", "world", "!");
  EXPECT_EQ(v.size(), 3);
  EXPECT_EQ(v.back(), "!");
}

TEST(s21_VectorTest, PushPopBack) {
  s21::s21_vector<int> v;
  v.push_back(42);
  EXPECT_EQ(v.back(), 42);
  v.pop_back();
  EXPECT_TRUE(v.empty());
}

TEST(s21_VectorTest, ReserveAndCapacity) {
  s21::s21_vector<int> v;
  v.reserve(100);
  EXPECT_GE(v.capacity(), 100);
  v.shrink_to_fit();
  EXPECT_EQ(v.capacity(), 0);
}

TEST(s21_VectorTest, MoveSemantics) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2(std::move(v1));
  EXPECT_EQ(v2.size(), 3);
  EXPECT_TRUE(v1.empty());
}
// Добавляем новые тесты:

TEST(s21_VectorTest, ConstOperatorBracket) {
  const s21::s21_vector<int> v = {1, 2, 3};
  EXPECT_EQ(v[1], 2);
  EXPECT_EQ(v[0], 1);
}

TEST(s21_VectorTest, ResizeEmpty) {
  s21::s21_vector<int> v;
  v.resize(5);
  EXPECT_EQ(v.size(), 5);
  EXPECT_GE(v.capacity(), 5);
}

TEST(s21_VectorTest, ResizeWithValue) {
  s21::s21_vector<int> v = {1, 2};
  v.resize(5, 42);
  EXPECT_EQ(v.size(), 5);
  EXPECT_EQ(v[2], 42);
  EXPECT_EQ(v[4], 42);
}

TEST(s21_VectorTest, ShrinkToFit) {
  s21::s21_vector<int> v;
  v.reserve(10);
  v.push_back(1);
  v.push_back(2);
  v.shrink_to_fit();
  EXPECT_EQ(v.capacity(), 2);
}

TEST(s21_VectorTest, DataMethod) {
  s21::s21_vector<int> v = {1, 2, 3};
  int* ptr = v.data();
  EXPECT_EQ(ptr[1], 2);
}

TEST(s21_VectorTest, ConstDataMethod) {
  const s21::s21_vector<int> v = {1, 2, 3};
  const int* ptr = v.data();
  EXPECT_EQ(ptr[2], 3);
}

TEST(s21_VectorTest, FrontBackMethods) {
  s21::s21_vector<std::string> v = {"first", "middle", "last"};
  EXPECT_EQ(v.front(), "first");
  EXPECT_EQ(v.back(), "last");
}

TEST(s21_VectorTest, InsertAtEnd) {
  s21::s21_vector<int> v = {1, 2};
  auto it = v.insert(v.end(), 3);
  EXPECT_EQ(*it, 3);
  EXPECT_EQ(v.size(), 3);
}

TEST(s21_VectorTest, EraseFromBegin) {
  s21::s21_vector<int> v = {1, 2, 3};
  v.erase(v.begin());
  EXPECT_EQ(v.size(), 2);
  EXPECT_EQ(v[0], 2);
}

TEST(s21_VectorTest, MoveAssignment) {
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2;
  v2 = std::move(v1);
  EXPECT_EQ(v2.size(), 3);
  EXPECT_TRUE(v1.empty());
}

TEST(s21_VectorTest, InsertManyEdgeCases) {
  s21::s21_vector<int> v;
  // Вставка в пустой вектор
  v.insert_many(v.begin(), 1);
  EXPECT_EQ(v.size(), 1);

  // Вставка без аргументов
  v.insert_many(v.end());
  EXPECT_EQ(v.size(), 1);
}

TEST(s21_VectorTest, InsertManyBackEdgeCases) {
  s21::s21_vector<int> v;
  // Вставка в пустой вектор
  v.insert_many_back(1, 2);
  EXPECT_EQ(v.size(), 2);

  // Вставка без аргументов
  v.insert_many_back();
  EXPECT_EQ(v.size(), 2);
}

TEST(s21_VectorTest, SwapMethod) {
  // Test 1: Swap non-empty vectors
  s21::s21_vector<int> v1 = {1, 2, 3};
  s21::s21_vector<int> v2 = {4, 5, 6, 7};

  size_t v1_size = v1.size();
  size_t v1_cap = v1.capacity();
  size_t v2_size = v2.size();
  size_t v2_cap = v2.capacity();

  v1.swap(v2);

  // Check sizes and capacities were swapped
  EXPECT_EQ(v1.size(), v2_size);
  EXPECT_EQ(v1.capacity(), v2_cap);
  EXPECT_EQ(v2.size(), v1_size);
  EXPECT_EQ(v2.capacity(), v1_cap);

  // Check elements were swapped
  EXPECT_EQ(v1[0], 4);
  EXPECT_EQ(v1[3], 7);
  EXPECT_EQ(v2[0], 1);
  EXPECT_EQ(v2[2], 3);

  // Test 2: Swap empty with non-empty
  s21::s21_vector<int> empty;
  v1.swap(empty);

  EXPECT_TRUE(v1.empty());
  EXPECT_EQ(empty.size(), v2_size);
  EXPECT_EQ(empty[0], 4);

  // Test 3: Swap empty vectors
  s21::s21_vector<int> empty2;
  empty.swap(empty2);

  EXPECT_TRUE(empty.empty());
  EXPECT_FALSE(empty2.empty());
}
