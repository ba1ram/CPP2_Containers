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

TEST(s21_ListTest, InsertTest) {
  s21_list<int> ls;

  // Вставка в пустой список
  auto it = ls.begin();
  ls.insert(it, 5);  // Вставляем 5 перед begin() (в начало)
  EXPECT_EQ(ls.front(), 5);  // Проверяем, что первый элемент теперь 5
  EXPECT_EQ(ls.back(), 5);  // Проверяем, что последний элемент тоже 5
  EXPECT_EQ(ls.size(), 1);  // Размер списка должен быть 1

  // Вставка в начало непустого списка
  ls.push_back(10);
  ls.push_back(20);
  it = ls.begin();
  ls.insert(it, 1);  // Вставляем 1 перед begin() (в начало)
  EXPECT_EQ(ls.front(), 1);  // Первый элемент теперь 1
  EXPECT_EQ(ls.size(), 4);  // Размер списка должен быть 4

  // Вставка в середину списка
  it = ls.begin();
  ++it;  // Перемещаем итератор на второй элемент (5)
  ls.insert(it, 3);  // Вставляем 3 перед вторым элементом
  EXPECT_EQ(*it, 5);  // Итератор по-прежнему указывает на 5
  EXPECT_EQ(ls.size(), 5);  // Размер списка должен быть 5

  // Вставка в конец списка
  it = ls.end();  // Итератор на end() (после последнего элемента)
  ls.insert(it, 30);  // Вставляем 30 перед end() (в конец)
  EXPECT_EQ(ls.back(), 30);  // Последний элемент теперь 30
  EXPECT_EQ(ls.size(), 6);  // Размер списка должен быть 6
}

TEST(s21_ListTest, EraseTest) {
  s21_list<int> ls;

  // 1. Удаление из пустого списка
  auto it = ls.begin();
  EXPECT_NO_THROW(ls.erase(it));  // Не должно быть ошибки

  // 2. Удаление единственного элемента
  ls.push_back(10);
  it = ls.begin();
  ls.erase(it);
  EXPECT_TRUE(ls.empty());  // Список должен быть пустым
  EXPECT_EQ(ls.size(), 0);  // Размер списка должен быть 0

  // 3. Удаление первого элемента (головы)
  ls.push_back(10);
  ls.push_back(20);
  ls.push_back(30);
  it = ls.begin();
  ls.erase(it);               // Удаляем 10
  EXPECT_EQ(ls.front(), 20);  // Первый элемент теперь 20
  EXPECT_EQ(ls.size(), 2);  // Размер списка должен быть 2

  // 4. Удаление последнего элемента (хвоста)
  it = ls.begin();
  ++it;                      // Перемещаем итератор на 30
  ls.erase(it);              // Удаляем 30
  EXPECT_EQ(ls.back(), 20);  // Последний элемент теперь 20
  EXPECT_EQ(ls.size(), 1);  // Размер списка должен быть 1

  // 5. Удаление элемента из середины списка
  ls.push_back(30);
  ls.push_back(40);
  it = ls.begin();
  ++it;                       // Перемещаем итератор на 30
  ls.erase(it);               // Удаляем 30
  EXPECT_EQ(ls.front(), 20);  // Первый элемент теперь 20
  EXPECT_EQ(ls.back(), 40);  // Последний элемент теперь 40
  EXPECT_EQ(ls.size(), 2);  // Размер списка должен быть 2

  // 6. Проверка размера списка после удаления
  it = ls.begin();
  ls.erase(it);             // Удаляем 20
  EXPECT_EQ(ls.size(), 1);  // Размер списка должен быть 1
  ls.erase(ls.begin());     // Удаляем 40
  EXPECT_TRUE(ls.empty());  // Список должен быть пустым
  EXPECT_EQ(ls.size(), 0);  // Размер списка должен быть 0
}