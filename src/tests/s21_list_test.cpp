#include <gtest/gtest.h>
#include "../code/s21_containers.h"

TEST(s21_ListTest, CreateTest) {
    s21_list<int> ls;

    EXPECT_TRUE(ls.empty());  // Проверка, что список пуст
    EXPECT_EQ(ls.size(), 0);
}