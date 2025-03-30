#include <gtest/gtest.h>

#include <stdexcept>

#include "../code/s21_containers.h"

TEST(s21_QueueTest, CreateTest) {
  s21_queue<int> qe;

  EXPECT_EQ(qe.size(), 0);
}