#include <gtest/gtest.h>

#include "../code/s21_containersplus.h"

TEST(s21_MultisetTest, DefaultConstructor) {
  s21::s21_multiset<int> ms;
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0u);
}

TEST(s21_MultisetTest, InitializerListConstructor) {
  s21::s21_multiset<int> ms{1, 2, 3, 2, 4};
  EXPECT_EQ(ms.size(), 5u);
  EXPECT_EQ(ms.count(2), 2u);
}

TEST(s21_MultisetTest, CopyConstructor) {
  s21::s21_multiset<int> original{1, 2, 3};
  s21::s21_multiset<int> copy = original;
  EXPECT_EQ(copy.size(), 3u);
  EXPECT_TRUE(copy.contains(2));
}

TEST(s21_MultisetTest, MoveConstructor) {
  s21::s21_multiset<int> original{1, 2, 3};
  s21::s21_multiset<int> moved = std::move(original);
  EXPECT_EQ(moved.size(), 3u);
  EXPECT_TRUE(moved.contains(2));
  EXPECT_TRUE(original.empty());
}

TEST(s21_MultisetTest, MoveAssignment) {
  s21::s21_multiset<int> a{1, 2};
  s21::s21_multiset<int> b;
  b = std::move(a);
  EXPECT_EQ(b.size(), 2u);
  EXPECT_TRUE(b.contains(1));
  EXPECT_TRUE(a.empty());
}

TEST(s21_MultisetTest, InsertAndCount) {
  s21::s21_multiset<int> ms;
  ms.insert(10);
  ms.insert(10);
  ms.insert(5);
  EXPECT_EQ(ms.count(10), 2u);
  EXPECT_EQ(ms.count(5), 1u);
  EXPECT_EQ(ms.count(99), 0u);
}

TEST(s21_MultisetTest, Erase) {
  s21::s21_multiset<int> ms{1, 2, 2, 3};
  auto it = ms.find(2);
  ms.erase(it);
  EXPECT_EQ(ms.count(2), 1u);
}

TEST(s21_MultisetTest, Clear) {
  s21::s21_multiset<int> ms{1, 2, 3};
  ms.clear();
  EXPECT_TRUE(ms.empty());
  EXPECT_EQ(ms.size(), 0u);
}

TEST(s21_MultisetTest, Swap) {
  s21::s21_multiset<int> a{1, 2};
  s21::s21_multiset<int> b{3};
  a.swap(b);
  EXPECT_TRUE(a.contains(3));
  EXPECT_TRUE(b.contains(1));
  EXPECT_EQ(a.size(), 1u);
  EXPECT_EQ(b.size(), 2u);
}

TEST(s21_MultisetTest, Find) {
  s21::s21_multiset<int> ms{5, 10, 15};
  auto it = ms.find(10);
  EXPECT_NE(it, ms.end());
  EXPECT_EQ(*it, 10);
}

TEST(s21_MultisetTest, Contains) {
  s21::s21_multiset<int> ms{7, 8, 9};
  EXPECT_TRUE(ms.contains(8));
  EXPECT_FALSE(ms.contains(99));
}

TEST(s21_MultisetTest, EqualRange) {
  s21::s21_multiset<int> ms{1, 2, 2, 2, 3};
  auto range = ms.equal_range(2);
  int count = 0;
  for (auto it = range.first; it != range.second; ++it) {
    EXPECT_EQ(*it, 2);
    ++count;
  }
  EXPECT_EQ(count, 3);
}

TEST(s21_MultisetTest, LowerBound) {
  s21::s21_multiset<int> ms{1, 3, 5};
  auto it = ms.lower_bound(2);
  EXPECT_EQ(*it, 3);
}

TEST(s21_MultisetTest, UpperBound) {
  s21::s21_multiset<int> ms{1, 3, 5};
  auto it = ms.upper_bound(3);
  EXPECT_EQ(*it, 5);
}

TEST(s21_MultisetTest, InsertMany) {
  s21::s21_multiset<int> ms;
  auto results = ms.insert_many(1, 2, 3, 2);
  EXPECT_EQ(ms.size(), 4u);
  EXPECT_EQ(ms.count(2), 2u);
  for (const auto& [it, _] : results) {
    EXPECT_NE(it, ms.end());
  }
}

TEST(s21_MultisetTest, Iteration) {
  s21::s21_multiset<int> ms{1, 3, 2};
  int sum = 0;
  for (int val : ms) sum += val;
  EXPECT_EQ(sum, 6);
}
