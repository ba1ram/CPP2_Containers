#include <gtest/gtest.h>

#include "../code/s21_containersplus.h"

TEST(s21_ArrayTest, DefaultConstructor) {
  s21::s21_array<int, 3> arr;
  EXPECT_FALSE(arr.empty());
  EXPECT_EQ(arr.size(), 3);
}

TEST(s21_ArrayTest, InitializerListConstructor) {
  s21::s21_array<int, 3> arr = {1, 2, 3};
  EXPECT_EQ(arr[0], 1);
  EXPECT_EQ(arr[1], 2);
  EXPECT_EQ(arr[2], 3);
  EXPECT_THROW((s21::s21_array<int, 2>{1, 2, 3}), std::invalid_argument);
}

TEST(s21_ArrayTest, AtMethod) {
  s21::s21_array<int, 3> arr = {1, 2, 3};
  EXPECT_EQ(arr.at(1), 2);
  EXPECT_THROW(arr.at(3), std::out_of_range);
}

TEST(s21_ArrayTest, FrontBack) {
  s21::s21_array<int, 4> arr = {1, 2, 3, 4};
  EXPECT_EQ(arr.front(), 1);
  EXPECT_EQ(arr.back(), 4);
}

TEST(s21_ArrayTest, Iterators) {
  s21::s21_array<int, 3> arr = {1, 2, 3};
  int sum = 0;
  for (auto it = arr.begin(); it != arr.end(); ++it) {
    sum += *it;
  }
  EXPECT_EQ(sum, 6);
}

TEST(s21_ArrayTest, FillMethod) {
  s21::s21_array<int, 5> arr;
  arr.fill(42);
  for (auto item : arr) {
    EXPECT_EQ(item, 42);
  }
}

TEST(s21_ArrayTest, SwapMethod) {
  s21::s21_array<int, 3> arr1 = {1, 2, 3};
  s21::s21_array<int, 3> arr2 = {4, 5, 6};
  arr1.swap(arr2);
  EXPECT_EQ(arr1[0], 4);
  EXPECT_EQ(arr2[0], 1);
}

TEST(s21_ArrayTest, MoveSemantics) {
  s21::s21_array<std::string, 2> arr1 = {"hello", "world"};
  s21::s21_array<std::string, 2> arr2(std::move(arr1));
  EXPECT_EQ(arr2[0], "hello");
  EXPECT_TRUE(arr1[0].empty());
}

TEST(s21_ArrayTest, ConstOperatorSquareBrackets) {
  const s21::s21_array<int, 3> arr = {10, 20, 30};
  EXPECT_EQ(arr[0], 10);
  EXPECT_EQ(arr[1], 20);
  EXPECT_EQ(arr[2], 30);
}

TEST(s21_ArrayTest, ConstAtMethod) {
  const s21::s21_array<int, 3> arr = {5, 15, 25};
  EXPECT_EQ(arr.at(2), 25);
  EXPECT_THROW(arr.at(3), std::out_of_range);
}

TEST(s21_ArrayTest, DataMethod) {
  s21::s21_array<int, 3> arr = {7, 8, 9};
  int* data_ptr = arr.data();
  EXPECT_EQ(data_ptr[0], 7);
  EXPECT_EQ(data_ptr[2], 9);
}

TEST(s21_ArrayTest, ConstDataMethod) {
  const s21::s21_array<int, 3> arr = {1, 2, 3};
  const int* data_ptr = arr.data();
  EXPECT_EQ(data_ptr[1], 2);
}

TEST(s21_ArrayTest, ConstBeginEnd) {
  const s21::s21_array<int, 3> arr = {3, 6, 9};
  auto it = arr.cbegin();
  EXPECT_EQ(*it, 3);
  ++it;
  EXPECT_EQ(*it, 6);
  ++it;
  EXPECT_EQ(*it, 9);
  ++it;
  EXPECT_EQ(it, arr.cend());
}

TEST(s21_ArrayTest, MaxSizeMethod) {
  s21::s21_array<double, 10> arr;
  EXPECT_EQ(arr.max_size(), 10);
}
TEST(s21_ArrayTest, ConstBeginEndMethods) {
  const s21::s21_array<int, 4> arr = {10, 20, 30, 40};
  s21::s21_array<int, 4>::const_iterator it = arr.begin();
  EXPECT_EQ(*it, 10);
  ++it;
  EXPECT_EQ(*it, 20);

  s21::s21_array<int, 4>::const_iterator end = arr.end();
  int count = 0;
  for (auto iter = arr.begin(); iter != end; ++iter) {
    ++count;
  }
  EXPECT_EQ(count, 4);
}
