#include <gtest/gtest.h>

#include "../code/s21_containers.h"

TEST(s21_ListTest, CreateTest) {
  s21_list<int> ls;

  EXPECT_TRUE(ls.empty());  // Проверка, что список пуст
  EXPECT_EQ(ls.size(), 0);
}

TEST(s21_ListTest, SizeTest) {
  s21_list<int> ls;

  ls.push_back(1);
  EXPECT_FALSE(ls.empty());  // Проверка, что список пуст
  EXPECT_EQ(ls.size(), 1);
}

TEST(s21_ListTest, ClearTest) {
  s21_list<int> ls;
  ls.clear();
  EXPECT_EQ(ls.size(), 0);
}

TEST(s21_ListTest, ClearTest1) {
  s21_list<int> ls;
  ls.push_back(1);
  ls.clear();
  EXPECT_EQ(ls.size(), 0);
}

TEST(s21_ListTest, PushBackTest) {
  s21_list<int> ls;

  ls.push_back(12);
  ls.push_back(13);
  EXPECT_FALSE(ls.empty());
  EXPECT_EQ(ls.size(), 2);
}

TEST(s21_ListTest, PushFrontTest) {
  s21_list<int> ls;

  ls.push_front(12);
  ls.push_front(13);
  EXPECT_FALSE(ls.empty());
  EXPECT_EQ(ls.size(), 2);
}

TEST(s21_ListTest, PopBackTest) {
  s21_list<int> ls;

  ls.push_front(12);
  ls.push_front(13);
  EXPECT_EQ(ls.size(), 2);
  ls.pop_back();
  EXPECT_EQ(ls.size(), 1);
  ls.pop_back();
  EXPECT_TRUE(ls.empty());
  EXPECT_EQ(ls.size(), 0);
}

TEST(s21_ListTest, PopFrontTest) {
  s21_list<int> ls;

  ls.push_front(12);
  ls.push_front(13);
  EXPECT_EQ(ls.size(), 2);
  ls.pop_front();
  EXPECT_EQ(ls.size(), 1);
  ls.pop_front();
  EXPECT_TRUE(ls.empty());
  EXPECT_EQ(ls.size(), 0);
}

TEST(s21_ListTest, FrontTest) {
  s21_list<int> ls;

  ls.push_front(12);
  ls.push_front(13);
  ls.push_back(17);

  EXPECT_EQ(ls.front(), 13);
}

TEST(s21_ListTest, FrontTest1) {
  s21_list<int> ls;

  // Ожидаем, что вызов ls.front() выбросит исключение std::out_of_range
  EXPECT_THROW(ls.front(), std::out_of_range);
}

TEST(s21_ListTest, BackTest) {
  s21_list<int> ls;

  ls.push_front(12);
  ls.push_front(13);
  ls.push_back(17);
  ls.push_back(18);

  EXPECT_EQ(ls.back(), 18);
}

TEST(s21_ListTest, BackTest1) {
  s21_list<int> ls;

  // Ожидаем, что вызов ls.front() выбросит исключение std::out_of_range
  EXPECT_THROW(ls.back(), std::out_of_range);
}
