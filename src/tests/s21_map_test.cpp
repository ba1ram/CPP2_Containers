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

TEST(s21_MapTest, InsertNewKey) {
  s21::s21_map<int, std::string> map;

  // Вставка нового элемента
  auto result = map.insert(1, "one");

  // Проверка результата
  EXPECT_TRUE(result.second);
  EXPECT_EQ(result.first->first, 1);
  EXPECT_EQ(result.first->second, "one");
  EXPECT_EQ(map.size(), 1);
}

TEST(s21_MapTest, InsertExistingKey) {
  s21::s21_map<int, std::string> map;
  map.insert(1, "one");

  // Попытка вставить существующий ключ
  auto result = map.insert(1, "another_one");

  // Проверка результата
  EXPECT_FALSE(result.second);
  EXPECT_EQ(result.first->first, 1);
  EXPECT_EQ(result.first->second, "one");  // Значение не изменилось
  EXPECT_EQ(map.size(), 1);
}

TEST(s21_MapTest, MultipleInsertions) {
  s21::s21_map<int, std::string> map;

  // Вставка нескольких элементов
  auto res1 = map.insert(1, "one");
  auto res2 = map.insert(2, "two");
  auto res3 = map.insert(3, "three");

  // Проверка результатов
  EXPECT_TRUE(res1.second);
  EXPECT_TRUE(res2.second);
  EXPECT_TRUE(res3.second);
  EXPECT_EQ(map.size(), 3);

  // Проверка значений
  EXPECT_EQ(map[1], "one");
  EXPECT_EQ(map[2], "two");
  EXPECT_EQ(map[3], "three");
}

TEST(s21_MapTest, InsertWithBalanceCheck) {
  s21::s21_map<int, std::string> map;

  // Вставка элементов, требующих балансировки
  for (int i = 0; i < 100; ++i) {
    map.insert(i, "value_" + std::to_string(i));
  }

  // Проверка размера и целостности данных
  EXPECT_EQ(map.size(), 100);
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(map[i], "value_" + std::to_string(i));
  }

  // Проверка свойств красно-черного дерева
  // (здесь можно добавить специальные проверки балансировки)
}

TEST(s21_MapTest, InsertStringKeys) {
  s21::s21_map<std::string, int> map;

  auto res1 = map.insert("apple", 5);
  auto res2 = map.insert("banana", 3);
  auto res3 = map.insert("apple", 7);  // Дубликат

  EXPECT_TRUE(res1.second);
  EXPECT_TRUE(res2.second);
  EXPECT_FALSE(res3.second);
  EXPECT_EQ(map.size(), 2);
  EXPECT_EQ(map["apple"], 5);  // Значение не изменилось
  EXPECT_EQ(map["banana"], 3);
}

TEST(s21_MapTest, InsertNewElement) {
  s21::s21_map<int, std::string> map;

  // Вставка нового элемента
  auto result = map.insert_or_assign(1, "one");

  EXPECT_TRUE(result.second);  // Вставка произошла
  EXPECT_EQ(result.first->first, 1);
  EXPECT_EQ(result.first->second, "one");
  EXPECT_EQ(map.size(), 1);
}

TEST(s21_MapTest, AssignExistingElement) {
  s21::s21_map<int, std::string> map;
  map.insert(1, "old_value");

  // Обновление существующего элемента
  auto result = map.insert_or_assign(1, "new_value");

  EXPECT_FALSE(result.second);  // Вставки не было
  EXPECT_EQ(result.first->first, 1);
  EXPECT_EQ(result.first->second, "new_value");
  EXPECT_EQ(map.size(), 1);  // Размер не изменился
}

TEST(s21_MapTest, MultipleOperations) {
  s21::s21_map<std::string, int> map;

  // Первая вставка
  auto res1 = map.insert_or_assign("apple", 5);
  EXPECT_TRUE(res1.second);
  EXPECT_EQ(map["apple"], 5);

  // Обновление значения
  auto res2 = map.insert_or_assign("apple", 10);
  EXPECT_FALSE(res2.second);
  EXPECT_EQ(map["apple"], 10);

  // Вставка нового элемента
  auto res3 = map.insert_or_assign("banana", 3);
  EXPECT_TRUE(res3.second);
  EXPECT_EQ(map["banana"], 3);

  EXPECT_EQ(map.size(), 2);
}

TEST(s21_MapTest, BalancePreservation) {
  s21::s21_map<int, int> map;

  // Вставка нескольких элементов с проверкой балансировки
  for (int i = 0; i < 100; ++i) {
    map.insert_or_assign(i, i * 2);
  }

  // Проверка значений и размера
  EXPECT_EQ(map.size(), 100);
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(map[i], i * 2);
  }

  // Обновление всех значений
  for (int i = 0; i < 100; ++i) {
    map.insert_or_assign(i, i * 3);
  }

  // Проверка обновленных значений
  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(map[i], i * 3);
  }
}