#include <gtest/gtest.h>

#include "../code/s21_containers.h"

TEST(s21_MapTest, CreateTest) {
  s21_map<int, int> mp;

  EXPECT_EQ(mp.size(), 0);
}

TEST(s21_MapTest, EmptyTest) {
  s21_map<int, int> mp;

  EXPECT_TRUE(mp.empty());
}

TEST(s21_MapTest, FirstInsertTest) {
  s21_map<int, std::string> map;

  // Вставка в пустое дерево
  auto res1 = map.insert({1, "one"});
  EXPECT_TRUE(res1.second);
  EXPECT_EQ(res1.first->first, 1);
  EXPECT_EQ(map.size(), 1);

  // Попытка вставить существующий ключ
  auto res2 = map.insert({1, "another one"});
  EXPECT_FALSE(res2.second);
  EXPECT_EQ(res2.first->first, 1);
  EXPECT_EQ(map.size(), 1);

  // Вставка нового ключа
  auto res3 = map.insert({2, "two"});
  EXPECT_TRUE(res3.second);
  EXPECT_EQ(map.size(), 2);
}
