#include <gtest/gtest.h>

#include "../code/s21_containers.h"

TEST(s21_MapTest, CreateTest) {
  s21_map<int, int> mp;

  EXPECT_EQ(mp.size(), 0);
}