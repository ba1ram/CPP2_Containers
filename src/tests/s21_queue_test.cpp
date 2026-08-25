#include <gtest/gtest.h>

#include <stdexcept>

#include "../code/s21_containers.h"

TEST(s21_QueueTest, CreateTest) {
  s21_queue<int> qe;

  EXPECT_EQ(qe.size(), 0);
}
TEST(s21_QueueTest, DefaultConstructor) {
  s21_queue<int> q;
  EXPECT_EQ(q.size(), 0);
  EXPECT_TRUE(q.empty());  // Если у тебя есть метод empty()
}
TEST(s21_QueueTest, InitializerListConstructor) {
  s21_queue<int> q = {1, 2, 3, 4, 5};
  EXPECT_EQ(q.size(), 5);
}

TEST(s21_QueueTest, CopyConstructor) {
  s21_queue<int> original = {1, 2, 3};
  s21_queue<int> copy(original);

  EXPECT_EQ(original.size(), copy.size());
}

TEST(s21_QueueTest, MoveConstructor) {
  s21_queue<int> original = {1, 2, 3};
  s21_queue<int> moved(std::move(original));

  EXPECT_EQ(moved.size(), 3);
  EXPECT_EQ(original.size(), 0);  // После перемещения original должен быть пуст
}
TEST(s21_QueueTest, MoveAssignment) {
  s21_queue<int> q1 = {1, 2, 3};
  s21_queue<int> q2 = {4, 5, 6};
  q2 = std::move(q1);

  EXPECT_EQ(q2.size(), 3);
  EXPECT_EQ(q1.size(), 0);  // q1 должен быть пуст после перемещения
}

TEST(s21_QueueTest, Front) {
  s21_queue<int> q = {10, 20, 30};
  EXPECT_EQ(q.front(), 10);
  q.pop();  // Если pop() реализован
  EXPECT_EQ(q.front(), 20);
}

TEST(s21_QueueTest, Back) {
  s21_queue<int> q = {10, 20, 30};
  EXPECT_EQ(q.back(), 30);
  q.push(40);  // Если push() реализован
  EXPECT_EQ(q.back(), 40);
}

TEST(s21_QueueTest, FrontBackEmpty) {
  s21_queue<int> q;
  EXPECT_THROW(q.front(), std::out_of_range);  // Если бросаем исключение
  EXPECT_THROW(q.back(), std::out_of_range);
}

TEST(s21_QueueTest, Push) {
  s21_queue<int> q;
  q.push(10);
  q.push(20);
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.front(), 10);  // Первый элемент
  EXPECT_EQ(q.back(), 20);   // Последний элемент
}

TEST(s21_QueueTest, Pop) {
  s21_queue<int> q = {10, 20, 30};
  q.pop();
  EXPECT_EQ(q.size(), 2);
  EXPECT_EQ(q.front(), 20);  // Новый первый элемент

  q.pop();
  q.pop();
  EXPECT_TRUE(q.empty());
  EXPECT_THROW(q.pop(), std::out_of_range);  // Попытка pop() из пустой очереди
}

TEST(s21_QueueTest, Swap) {
  s21_queue<int> q1 = {1, 2, 3};
  s21_queue<int> q2 = {4, 5};

  q1.swap(q2);

  EXPECT_EQ(q1.size(), 2);
  EXPECT_EQ(q2.size(), 3);
  EXPECT_EQ(q1.front(), 4);  // Проверяем содержимое после обмена
  EXPECT_EQ(q2.back(), 3);
}

TEST(s21_QueueTest, InsertManyBack) {
  s21_queue<int> q;
  q.insert_many_back(1, 2, 3);

  EXPECT_EQ(q.size(), 3);
  EXPECT_EQ(q.front(), 1);
  EXPECT_EQ(q.back(), 3);

  q.insert_many_back(4, 5);
  EXPECT_EQ(q.size(), 5);
  EXPECT_EQ(q.back(), 5);
}