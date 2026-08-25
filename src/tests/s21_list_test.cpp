#include <gtest/gtest.h>

#include "../code/s21_containers.h"

TEST(s21_ListTest, CopyConstrTest) {
  s21_list<int> ls;
  ls.push_back(20);
  s21_list<int> ls2(ls);

  EXPECT_FALSE(ls2.empty());  // Проверка, что список пуст
  EXPECT_EQ(ls2.size(), 1);
}

TEST(s21_ListTest, MoveConstrTest) {
  s21_list<int> ls = {1, 2, 3};
  s21_list<int> ls2(std::move(ls));

  EXPECT_TRUE(ls.empty());    // Проверка, что список пуст
  EXPECT_FALSE(ls2.empty());  // Проверка, что список пуст
  EXPECT_EQ(ls.size(), 0);
  EXPECT_EQ(ls2.size(), 3);
}

TEST(s21_ListTest, SizeConstructorTest) {
  s21_list<int> ls(30);

  EXPECT_FALSE(ls.empty());  // Проверка, что список пуст
  EXPECT_EQ(ls.size(), 30);
}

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

TEST(s21_ListTest, CopyAssignment) {
  s21_list<int> list1 = {1, 2, 3};
  s21_list<int> list2;
  list2 = list1;  // Копируем list1 в list2

  // Проверяем, что list2 содержит те же элементы
  ASSERT_EQ(list2.size(), 3);
  ASSERT_EQ(list2.front(), 1);
  ASSERT_EQ(list2.back(), 3);

  // Проверяем, что list1 не изменился
  ASSERT_EQ(list1.size(), 3);
}

TEST(s21_ListTest, SwapNonEmptyLists) {
  s21_list<int> list1 = {1, 2, 3};
  s21_list<int> list2 = {4, 5, 6, 7};

  list1.swap(list2);

  // Проверяем list1
  ASSERT_EQ(list1.size(), 4);
  ASSERT_EQ(list1.front(), 4);
  ASSERT_EQ(list1.back(), 7);

  // Проверяем list2
  ASSERT_EQ(list2.size(), 3);
  ASSERT_EQ(list2.front(), 1);
  ASSERT_EQ(list2.back(), 3);
}

TEST(s21_ListTest, MergeSortedLists) {
  s21_list<int> list1 = {1, 3, 5};
  s21_list<int> list2 = {2, 4, 6};

  list1.merge(list2);

  // Проверяем list1
  ASSERT_EQ(list1.size(), 6);
  ASSERT_EQ(list1.front(), 1);
  ASSERT_EQ(list1.back(), 6);

  // Проверяем, что list2 пуст
  ASSERT_TRUE(list2.empty());
}

TEST(s21_ListTest, MergeSortedLists1) {
  s21_list<int> list1 = {1, 3, 5};

  list1.merge(list1);

  // Проверяем list1
  ASSERT_EQ(list1.size(), 3);
}

TEST(s21_ListTest, MergeSortedLists2) {
  s21_list<int> list1 = {1, 3, 5, 3, 7};
  s21_list<int> list2 = {2, 4, 6};

  list1.merge(list2);

  // Проверяем list1
  ASSERT_EQ(list1.size(), 8);
  ASSERT_EQ(list1.front(), 1);
  ASSERT_EQ(list1.back(), 7);

  // Проверяем, что list2 пуст
  ASSERT_TRUE(list2.empty());
}
TEST(s21_ListTest, InsertMany) {
  s21_list<int> list = {1, 2, 3};
  auto it = list.begin();
  ++it;  // Итератор указывает на 2

  list.insert_many(it, 10, 20, 30);  // Вставляем перед 2

  ASSERT_EQ(list.size(), 6);
  auto check = list.begin();
  ASSERT_EQ(*check, 1);
  ++check;
  ASSERT_EQ(*check, 10);
  ++check;
  ASSERT_EQ(*check, 20);
  ++check;
  ASSERT_EQ(*check, 30);
  ++check;
  ASSERT_EQ(*check, 2);
  ++check;
  ASSERT_EQ(*check, 3);
}
TEST(s21_ListTest, InsertManyMiddle) {
  s21_list<int> list = {1, 2, 5};
  auto it = list.begin();
  ++it;
  ++it;  // Итератор указывает на 5

  list.insert_many(it, 3, 4);  // Вставляем перед 5

  ASSERT_EQ(list.size(), 5);
  auto check = list.begin();
  EXPECT_EQ(*check++, 1);
  EXPECT_EQ(*check++, 2);
  EXPECT_EQ(*check++, 3);
  EXPECT_EQ(*check++, 4);
  EXPECT_EQ(*check, 5);
}

TEST(s21_ListTest, InsertManyBegin) {
  s21_list<int> list = {3, 4};
  auto it = list.begin();

  list.insert_many(it, 1, 2);  // Вставляем в начало

  ASSERT_EQ(list.size(), 4);
  auto check = list.begin();
  EXPECT_EQ(*check++, 1);
  EXPECT_EQ(*check++, 2);
  EXPECT_EQ(*check++, 3);
  EXPECT_EQ(*check, 4);
}

TEST(s21_ListTest, InsertManyEnd) {
  s21_list<int> list = {1, 2};

  list.insert_many(list.end(), 3, 4);  // Вставляем в конец

  ASSERT_EQ(list.size(), 4);
  auto check = list.begin();
  EXPECT_EQ(*check++, 1);
  EXPECT_EQ(*check++, 2);
  EXPECT_EQ(*check++, 3);
  EXPECT_EQ(*check, 4);
}

TEST(s21_ListTest, InsertManyEmpty) {
  s21_list<int> list;

  list.insert_many(list.begin(), 1, 2, 3);  // Вставка в пустой список

  ASSERT_EQ(list.size(), 3);
  auto check = list.begin();
  EXPECT_EQ(*check++, 1);
  EXPECT_EQ(*check++, 2);
  EXPECT_EQ(*check, 3);
}

TEST(s21_ListTest, InsertManyBackNonEmpty) {
  s21_list<int> list = {1, 2};

  list.insert_many_back(3, 4, 5);

  ASSERT_EQ(list.size(), 5);
  auto it = list.begin();
  EXPECT_EQ(*it++, 1);
  EXPECT_EQ(*it++, 2);
  EXPECT_EQ(*it++, 3);
  EXPECT_EQ(*it++, 4);
  EXPECT_EQ(*it, 5);
}

TEST(s21_ListTest, InsertManyBackEmpty) {
  s21_list<int> list;

  list.insert_many_back(1, 2);

  ASSERT_EQ(list.size(), 2);
  auto it = list.begin();
  EXPECT_EQ(*it++, 1);
  EXPECT_EQ(*it, 2);
}

TEST(s21_ListTest, InsertManyBackSingleArg) {
  s21_list<std::string> list;

  list.insert_many_back("hello");

  ASSERT_EQ(list.size(), 1);
  EXPECT_EQ(list.front(), "hello");
}

TEST(s21_ListTest, InsertManyFrontNonEmpty) {
  s21_list<int> list = {4, 5};

  list.insert_many_front(1, 2, 3);

  ASSERT_EQ(list.size(), 5);
  auto it = list.begin();
  EXPECT_EQ(*it++, 1);  // Последний аргумент становится первым
  EXPECT_EQ(*it++, 2);
  EXPECT_EQ(*it++, 3);
  EXPECT_EQ(*it++, 4);
  EXPECT_EQ(*it, 5);
}

TEST(s21_ListTest, InsertManyFrontEmpty) {
  s21_list<int> list;

  list.insert_many_front(1, 2, 3);

  ASSERT_EQ(list.size(), 3);
  auto it = list.begin();
  EXPECT_EQ(*it++, 1);
  EXPECT_EQ(*it++, 2);
  EXPECT_EQ(*it, 3);
}
