#include <gtest/gtest.h>

#include <stdexcept>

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

// 1. Удаление единственного элемента
TEST(s21_MapTest, EraseOnlyElement) {
  s21::s21_map<int, std::string> map;
  map.insert({1, "one"});

  map.erase(map.begin());

  EXPECT_TRUE(map.empty());
  EXPECT_EQ(map.size(), 0);
  EXPECT_EQ(map.begin(), map.end());
}

// 2. Удаление корневого элемента (с двумя потомками)
TEST(s21_MapTest, EraseRootWithTwoChildren) {
  s21::s21_map<int, int> map;
  map.insert({2, 20});
  map.insert({1, 10});
  map.insert({3, 30});

  map.erase(map.find(2));

  EXPECT_EQ(map.size(), 2);
  EXPECT_EQ(map[1], 10);
  EXPECT_EQ(map[3], 30);
  EXPECT_EQ(map.find(2), map.end());
}

// 3. Удаление листа (нет потомков)
TEST(s21_MapTest, EraseLeafNode) {
  s21::s21_map<int, std::string> map;
  map.insert({2, "two"});
  map.insert({1, "one"});
  map.insert({3, "three"});

  map.erase(map.find(1));

  EXPECT_EQ(map.size(), 2);
  EXPECT_EQ(map.begin()->first, 2);
  EXPECT_EQ((++map.begin())->first, 3);
}

// 4. Удаление узла с одним потомком (правым)
TEST(s21_MapTest, EraseNodeWithRightChild) {
  s21::s21_map<int, int> map;
  map.insert({3, 30});
  map.insert({2, 20});
  map.insert({4, 40});
  map.insert({5, 50});

  map.erase(map.find(4));

  EXPECT_EQ(map.size(), 3);
  EXPECT_EQ(map[5], 50);  // Проверяем, что правый потомок поднялся
}

// 5. Удаление узла с одним потомком (левым)
TEST(s21_MapTest, EraseNodeWithLeftChild) {
  s21::s21_map<int, int> map;
  map.insert({3, 30});
  map.insert({1, 10});
  map.insert({4, 40});
  map.insert({0, 0});

  map.erase(map.find(1));

  EXPECT_EQ(map.size(), 3);
  EXPECT_EQ(map[0], 0);  // Проверяем, что левый потомок поднялся
}

// 7. Удаление с последующей вставкой
TEST(s21_MapTest, EraseAndReinsert) {
  s21::s21_map<std::string, int> map;
  map.insert({"apple", 5});
  map.insert({"banana", 3});

  map.erase(map.find("apple"));

  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(map.begin()->first, "banana");

  map.insert({"apple", 7});
  EXPECT_EQ(map.size(), 2);
  EXPECT_EQ(map["apple"], 7);
}

// 8. Удаление несуществующего элемента
TEST(s21_MapTest, EraseNonExistentElement) {
  s21::s21_map<int, int> map;
  map.insert({1, 10});

  auto it = map.find(42);
  EXPECT_NO_THROW(map.erase(it));
  EXPECT_EQ(map.size(), 1);
}

// 10. Удаление из середины (основной тест, который не проходил)
TEST(s21_MapTest, EraseFromMiddle) {
  s21::s21_map<int, std::string> map;
  map.insert({2, "two"});
  map.insert({1, "one"});
  map.insert({3, "three"});
  map.insert({4, "four"});

  auto it = map.find(2);
  map.erase(it);

  EXPECT_EQ(map.size(), 3);

  auto begin = map.begin();
  EXPECT_EQ(begin->first, 1);
  EXPECT_EQ(begin->second, "one");

  auto next = ++begin;
  EXPECT_EQ(next->first, 3);
  EXPECT_EQ(next->second, "three");

  auto last = ++next;
  EXPECT_EQ(last->first, 4);
  EXPECT_EQ(last->second, "four");
}

// 11. Удаление с проверкой итераторов
TEST(s21_MapTest, IteratorValidityAfterErase) {
  s21::s21_map<int, int> map;
  for (int i = 0; i < 5; ++i) {
    map.insert({i, i});
  }

  auto it1 = map.begin();
  auto it2 = ++map.begin();
  auto it3 = ++(++map.begin());

  map.erase(it2);

  // Проверяем, что остальные итераторы остались валидными
  EXPECT_EQ(it1->first, 0);
  EXPECT_EQ(it3->first, 2);

  // Проверяем, что можно продолжать итерацию
  auto it = map.begin();
  EXPECT_EQ(it->first, 0);
  ++it;
  EXPECT_EQ(it->first, 2);
  ++it;
  EXPECT_EQ(it->first, 3);
  ++it;
  EXPECT_EQ(it->first, 4);
  ++it;
  EXPECT_EQ(it, map.end());
}

// 12. Удаление с чередованием вставок и удалений
TEST(s21_MapTest, MixedInsertAndErase) {
  s21::s21_map<int, std::string> map;

  map.insert({1, "one"});
  map.insert({2, "two"});
  map.erase(map.find(1));

  EXPECT_EQ(map.size(), 1);
  EXPECT_EQ(map.begin()->first, 2);

  map.insert({3, "three"});
  map.insert({1, "one-new"});

  EXPECT_EQ(map.size(), 3);
  EXPECT_EQ(map[1], "one-new");

  map.erase(map.find(2));
  EXPECT_EQ(map.size(), 2);

  auto it = map.begin();
  EXPECT_EQ(it->first, 1);
  ++it;
  EXPECT_EQ(it->first, 3);
}

TEST(s21_MapTest, EraseFixupCase3) {
  s21::s21_map<int, int> map;
  // Создаем структуру дерева, которая приведет к случаю 3
  map.insert({5, 50});  // корень (черный)
  map.insert({3, 30});  // левый ребенок (красный)
  map.insert({7, 70});  // правый ребенок (черный)
  map.insert({2, 20});  // левый ребенок от 3 (черный)
  map.insert({4, 40});  // правый ребенок от 3 (черный)
  map.insert({6, 60});  // левый ребенок от 7 (красный)

  // Удаляем 2, чтобы вызвать случай 3
  map.erase(map.find(2));

  // Проверяем структуру дерева после удаления
  EXPECT_EQ(map.size(), 5);
  EXPECT_NE(map.find(3), map.end());
  EXPECT_NE(map.find(4), map.end());
  EXPECT_NE(map.find(5), map.end());
  EXPECT_NE(map.find(6), map.end());
  EXPECT_NE(map.find(7), map.end());
}

TEST(s21_MapTest, EraseFixupCase4) {
  s21::s21_map<int, int> map;
  // Создаем структуру дерева, которая приведет к случаю 4
  map.insert({5, 50});  // корень (черный)
  map.insert({3, 30});  // левый ребенок (красный)
  map.insert({7, 70});  // правый ребенок (черный)
  map.insert({2, 20});  // левый ребенок от 3 (черный)
  map.insert({4, 40});  // правый ребенок от 3 (черный)
  map.insert({6, 60});  // левый ребенок от 7 (красный)
  map.insert({8, 80});  // правый ребенок от 7 (красный)

  // Удаляем 2, чтобы вызвать случай 4
  map.erase(map.find(2));

  // Проверяем структуру дерева после удаления
  EXPECT_EQ(map.size(), 6);
  EXPECT_NE(map.find(3), map.end());
  EXPECT_NE(map.find(4), map.end());
  EXPECT_NE(map.find(5), map.end());
  EXPECT_NE(map.find(6), map.end());
  EXPECT_NE(map.find(7), map.end());
  EXPECT_NE(map.find(8), map.end());
}
TEST(s21_MapTest, EraseFixupMirrorCase3) {
  s21::s21_map<int, int> map;
  // Создаем структуру дерева, которая приведет к симметричному случаю 3
  map.insert({5, 50});  // корень (черный)
  map.insert({7, 70});  // правый ребенок (красный)
  map.insert({3, 30});  // левый ребенок (черный)
  map.insert({6, 60});  // левый ребенок от 7 (черный)
  map.insert({8, 80});  // правый ребенок от 7 (черный)
  map.insert({4, 40});  // правый ребенок от 3 (красный)

  // Удаляем 8, чтобы вызвать симметричный случай 3
  map.erase(map.find(8));

  // Проверяем структуру дерева после удаления
  EXPECT_EQ(map.size(), 5);
  EXPECT_NE(map.find(3), map.end());
  EXPECT_NE(map.find(4), map.end());
  EXPECT_NE(map.find(5), map.end());
  EXPECT_NE(map.find(6), map.end());
  EXPECT_NE(map.find(7), map.end());
}
TEST(s21_MapTest, EraseFixupMirrorCase4) {
  s21::s21_map<int, int> map;
  // Создаем структуру дерева, которая приведет к симметричному случаю 4
  map.insert({5, 50});  // корень (черный)
  map.insert({7, 70});  // правый ребенок (красный)
  map.insert({3, 30});  // левый ребенок (черный)
  map.insert({2, 20});  // левый ребенок от 3 (красный)
  map.insert({6, 60});  // левый ребенок от 7 (черный)
  map.insert({8, 80});  // правый ребенок от 7 (черный)
  map.insert({4, 40});  // правый ребенок от 3 (красный)

  // Удаляем 8, чтобы вызвать симметричный случай 4
  map.erase(map.find(8));

  // Проверяем структуру дерева после удаления
  EXPECT_EQ(map.size(), 6);
  EXPECT_NE(map.find(2), map.end());
  EXPECT_NE(map.find(3), map.end());
  EXPECT_NE(map.find(4), map.end());
  EXPECT_NE(map.find(5), map.end());
  EXPECT_NE(map.find(6), map.end());
  EXPECT_NE(map.find(7), map.end());
}
TEST(s21_MapTest, EraseFixupMirrorCase1) {
  s21::s21_map<int, int> map;
  // Строим дерево, где брат будет красным
  map.insert({5, 50});  // корень (черный)
  map.insert({7, 70});  // правый ребенок (черный)
  map.insert({3, 30});  // левый ребенок (красный) <- брат
  map.insert({6, 60});  // лист
  map.insert({2, 20});  // дети красного брата
  map.insert({4, 40});  // дети красного брата

  // Удаляем 6, чтобы вызвать случай 1 для правого поддерева
  map.erase(map.find(6));

  // Проверяем, что дерево осталось корректным
  EXPECT_EQ(map.size(), 5);
  EXPECT_NE(map.find(2), map.end());
  EXPECT_NE(map.find(3), map.end());
  EXPECT_NE(map.find(4), map.end());
  EXPECT_NE(map.find(5), map.end());
  EXPECT_NE(map.find(7), map.end());
}
TEST(s21_MapTest, EraseFixupMirrorCase22) {
  s21::s21_map<int, int> map;
  // Строим дерево, где оба ребенка брата черные
  map.insert({5, 50});  // корень (черный)
  map.insert({7, 70});  // правый ребенок (черный)
  map.insert({3, 30});  // левый ребенок (черный) <- брат
  map.insert({6, 60});  // лист
  map.insert({2, 20});  // оба ребенка черные
  map.insert({4, 40});  // оба ребенка черные

  // Удаляем 6, чтобы вызвать случай 2 для правого поддерева
  map.erase(map.find(6));

  EXPECT_EQ(map.size(), 5);
  // Проверяем свойства дерева
}
TEST(s21_MapTest, EraseFixupMirrorCase33) {
  s21::s21_map<int, int> map;
  // Строим дерево для случая 3
  map.insert({5, 50});  // корень (черный)
  map.insert({7, 70});  // правый ребенок (черный)
  map.insert({3, 30});  // левый ребенок (черный) <- брат
  map.insert({6, 60});  // лист
  map.insert({4, 40});  // правый ребенок брата (красный)

  // Удаляем 6, чтобы вызвать случай 3 для правого поддерева
  map.erase(map.find(6));

  EXPECT_EQ(map.size(), 4);
}
TEST(s21_MapTest, EraseFixupMirrorCase44) {
  s21::s21_map<int, int> map;
  // Строим дерево для случая 4
  map.insert({5, 50});  // корень (черный)
  map.insert({7, 70});  // правый ребенок (черный)
  map.insert({3, 30});  // левый ребенок (черный) <- брат
  map.insert({6, 60});  // лист
  map.insert({2, 20});  // левый ребенок брата (красный)
  map.insert({4, 40});  // правый ребенок брата

  // Удаляем 6, чтобы вызвать случай 4 для правого поддерева
  map.erase(map.find(6));

  EXPECT_EQ(map.size(), 5);
}
TEST(s21_MapTest, AccessExistingElement) {
  s21::s21_map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  map.insert({3, "three"});

  // Неконстантная версия
  EXPECT_EQ(map.at(1), "one");
  EXPECT_EQ(map.at(2), "two");
  EXPECT_EQ(map.at(3), "three");

  // Константная версия
  const auto& cmap = map;
  EXPECT_EQ(cmap.at(1), "one");
  EXPECT_EQ(cmap.at(3), "three");
}

TEST(s21_MapTest, AccessNonExistingElement) {
  s21::s21_map<std::string, int> map;
  map.insert({"apple", 5});
  map.insert({"banana", 3});

  EXPECT_THROW(map.at("orange"), std::out_of_range);

  // Для строкового ключа передаем строку, а не int
  EXPECT_THROW(map.at(std::string("pear")), std::out_of_range);
}

TEST(s21_MapTest, AfterEraseOperations) {
  s21::s21_map<int, double> map;
  for (int i = 0; i < 10; ++i) {
    map.insert({i, i * 1.1});
  }

  // Удаляем через find() чтобы получить итератор
  map.erase(map.find(3));
  map.erase(map.find(7));

  EXPECT_EQ(map.at(2), 2 * 1.1);
  EXPECT_EQ(map.at(5), 5 * 1.1);
  EXPECT_THROW(map.at(3), std::out_of_range);
  EXPECT_THROW(map.at(7), std::out_of_range);
}

TEST(s21_MapTest, StringKeysComplexObjects) {
  s21::s21_map<std::string, std::vector<int>> map;
  map.insert({"first", {1, 2, 3}});
  map.insert({"second", {4, 5, 6}});

  const auto& cmap = map;
  EXPECT_EQ(cmap.at("second")[1], 5);  // Теперь работает с const-версией
}

TEST(s21_MapTest, BasicContains) {
  s21::s21_map<int, std::string> map;
  map.insert({1, "one"});
  map.insert({2, "two"});
  map.insert({3, "three"});

  EXPECT_TRUE(map.contains(1));
  EXPECT_TRUE(map.contains(2));
  EXPECT_TRUE(map.contains(3));
  EXPECT_FALSE(map.contains(0));
  EXPECT_FALSE(map.contains(4));
}

TEST(s21_MapTest, EmptyMap) {
  s21::s21_map<std::string, int> empty_map;

  EXPECT_FALSE(empty_map.contains("any_key"));
  EXPECT_FALSE(empty_map.contains(""));
}

TEST(s21_MapTest, AfterErase) {
  s21::s21_map<int, double> map;
  for (int i = 0; i < 10; ++i) {
    map.insert({i, i * 1.1});
  }

  // Проверяем перед удалением
  EXPECT_TRUE(map.contains(5));

  // Удаляем элемент
  map.erase(map.find(5));

  // Проверяем после удаления
  EXPECT_FALSE(map.contains(5));
  EXPECT_TRUE(map.contains(4));
  EXPECT_TRUE(map.contains(6));
}

TEST(s21_MapTest, StringKeys) {
  s21::s21_map<std::string, int> map;
  map.insert({"apple", 5});
  map.insert({"banana", 3});
  map.insert({"orange", 7});

  EXPECT_TRUE(map.contains("apple"));
  EXPECT_TRUE(map.contains("banana"));
  EXPECT_FALSE(map.contains("pear"));
  EXPECT_FALSE(map.contains("Apple"));  // Проверка регистрозависимости
}

TEST(s21_MapTest, StressTest) {
  s21::s21_map<int, int> map;
  const int N = 10000;

  // Заполняем
  for (int i = 0; i < N; ++i) {
    map.insert({i, i * 2});
  }

  // Проверяем все элементы
  for (int i = 0; i < N; ++i) {
    EXPECT_TRUE(map.contains(i));
  }

  // Проверяем несуществующие элементы
  EXPECT_FALSE(map.contains(-1));
  EXPECT_FALSE(map.contains(N));
  EXPECT_FALSE(map.contains(N + 1));
}

TEST(s21_MapTest, SwapEmptyWithNonEmpty) {
  s21::s21_map<int, std::string> map1;
  s21::s21_map<int, std::string> map2;
  map2.insert({1, "one"});
  map2.insert({2, "two"});

  map1.swap(map2);

  EXPECT_TRUE(map1.contains(1));
  EXPECT_TRUE(map1.contains(2));
  EXPECT_EQ(map1.size(), 2);

  EXPECT_FALSE(map2.contains(1));
  EXPECT_FALSE(map2.contains(2));
  EXPECT_TRUE(map2.empty());
}

TEST(s21_MapTest, SwapTwoNonEmptyMaps) {
  s21::s21_map<std::string, int> map1;
  map1.insert({"apple", 5});
  map1.insert({"banana", 3});

  s21::s21_map<std::string, int> map2;
  map2.insert({"orange", 7});
  map2.insert({"pear", 4});
  map2.insert({"grape", 2});

  map1.swap(map2);

  // Проверяем map1 после swap
  EXPECT_EQ(map1.size(), 3);
  EXPECT_TRUE(map1.contains("orange"));
  EXPECT_TRUE(map1.contains("pear"));
  EXPECT_TRUE(map1.contains("grape"));
  EXPECT_FALSE(map1.contains("apple"));

  // Проверяем map2 после swap
  EXPECT_EQ(map2.size(), 2);
  EXPECT_TRUE(map2.contains("apple"));
  EXPECT_TRUE(map2.contains("banana"));
  EXPECT_FALSE(map2.contains("orange"));
}

TEST(s21_MapTest, SwapWithSelf) {
  s21::s21_map<int, double> map;
  map.insert({1, 1.1});
  map.insert({2, 2.2});

  map.swap(map);  // swap с самим собой

  // Проверяем, что состояние не изменилось
  EXPECT_EQ(map.size(), 2);
  EXPECT_TRUE(map.contains(1));
  EXPECT_TRUE(map.contains(2));
  EXPECT_EQ(map.at(1), 1.1);
}

TEST(s21_MapTest, SwapLargeMaps) {
  s21::s21_map<int, int> map1;
  s21::s21_map<int, int> map2;
  const int N = 1000;

  // Заполняем map1
  for (int i = 0; i < N; ++i) {
    map1.insert({i, i * 2});
  }

  // Заполняем map2 другими значениями
  for (int i = 0; i < N; ++i) {
    map2.insert({i + N, i * 3});
  }

  map1.swap(map2);

  // Проверяем map1
  EXPECT_EQ(map1.size(), N);
  for (int i = 0; i < N; ++i) {
    EXPECT_TRUE(map1.contains(i + N));
    EXPECT_EQ(map1.at(i + N), i * 3);
  }

  // Проверяем map2
  EXPECT_EQ(map2.size(), N);
  for (int i = 0; i < N; ++i) {
    EXPECT_TRUE(map2.contains(i));
    EXPECT_EQ(map2.at(i), i * 2);
  }
}

TEST(s21_MapTest, IteratorsAfterSwap) {
  s21::s21_map<int, std::string> map1;
  map1.insert({1, "one"});
  auto it1 = map1.begin();

  s21::s21_map<int, std::string> map2;
  map2.insert({2, "two"});
  auto it2 = map2.begin();

  map1.swap(map2);

  // Проверяем, что итераторы остаются валидными
  EXPECT_EQ(it1->first, 1);
  EXPECT_EQ(it1->second, "one");

  EXPECT_EQ(it2->first, 2);
  EXPECT_EQ(it2->second, "two");
}

TEST(s21_MapTest, InitializerList) {
  s21::s21_map<int, std::string> map{{1, "one"}, {2, "two"}, {3, "three"}};

  EXPECT_EQ(map.size(), 3);
  EXPECT_EQ(map.at(1), "one");
  EXPECT_EQ(map.at(2), "two");
  EXPECT_EQ(map.at(3), "three");
}

TEST(s21_MapTest, CopyConstructor) {
  s21::s21_map<int, int> original;
  original.insert({1, 10});
  original.insert({2, 20});

  s21::s21_map<int, int> copy(original);

  EXPECT_EQ(original.size(), 2);
  EXPECT_EQ(copy.size(), 2);
  EXPECT_EQ(copy.at(1), 10);
  EXPECT_EQ(copy.at(2), 20);

  // Проверяем, что это действительно копия
  copy.at(1) = 100;
  EXPECT_EQ(original.at(1), 10);
  EXPECT_EQ(copy.at(1), 100);
}

TEST(s21_MapTest, MoveAssignment) {
  s21::s21_map<char, bool> map1;
  map1.insert({'a', true});
  map1.insert({'b', false});

  s21::s21_map<char, bool> map2;
  map2 = std::move(map1);

  EXPECT_TRUE(map1.empty());
  EXPECT_EQ(map2.size(), 2);
  EXPECT_TRUE(map2.at('a'));
  EXPECT_FALSE(map2.at('b'));

  // Проверка самоприсваивания
  map2 = std::move(map2);
  EXPECT_EQ(map2.size(), 2);
}

TEST(s21_MapTest, EmptyInitializerList) {
  s21::s21_map<int, int> map{};
  EXPECT_TRUE(map.empty());
}

TEST(s21_MapTest, LargeInitializerList) {
  std::initializer_list<s21::s21_map<int, int>::value_type> items = {
      {1, 1},  {2, 4},  {3, 9},  {4, 16}, {5, 25},
      {6, 36}, {7, 49}, {8, 64}, {9, 81}, {10, 100}};

  s21::s21_map<int, int> map(items);

  EXPECT_EQ(map.size(), 10);
  EXPECT_EQ(map.at(5), 25);
  EXPECT_EQ(map.at(10), 100);
}

TEST(s21_MapTest, ChainAssignment) {
  s21::s21_map<int, int> map1, map2, map3;
  map1.insert({1, 10});

  map3 = map2 = std::move(map1);

  EXPECT_TRUE(map1.empty());
  EXPECT_TRUE(map2.size() == 1);
  EXPECT_TRUE(map3.size() == 1);
  EXPECT_EQ(map2.at(1), 10);
  EXPECT_EQ(map3.at(1), 10);
}

TEST(s21_MapTest, InsertManyBasic) {
  s21::s21_map<int, std::string> map;

  // Вставка нескольких элементов
  auto results =
      map.insert_many(std::make_pair(1, "one"), std::make_pair(2, "two"),
                      std::make_pair(3, "three"));

  EXPECT_EQ(map.size(), 3);
  EXPECT_EQ(results.size(), 3);

  // Проверка результатов вставки
  EXPECT_TRUE(results[0].second);  // Вставка успешна
  EXPECT_TRUE(results[1].second);
  EXPECT_TRUE(results[2].second);

  // Проверка значений
  EXPECT_EQ(map[1], "one");
  EXPECT_EQ(map[2], "two");
  EXPECT_EQ(map[3], "three");
}

TEST(s21_MapTest, InsertManyDuplicate) {
  s21::s21_map<int, int> map = {{1, 10}, {2, 20}};

  // Попытка вставить дубликаты и новые ключи
  auto results = map.insert_many(std::make_pair(1, 100),  // Дубликат
                                 std::make_pair(3, 30),   // Новый
                                 std::make_pair(2, 200)   // Дубликат
  );

  EXPECT_EQ(map.size(), 3);
  EXPECT_EQ(results.size(), 3);

  // Проверка результатов
  EXPECT_FALSE(results[0].second);  // Вставка не выполнена
  EXPECT_TRUE(results[1].second);   // Вставка успешна
  EXPECT_FALSE(results[2].second);  // Вставка не выполнена

  // Проверка, что значения не изменились
  EXPECT_EQ(map[1], 10);
  EXPECT_EQ(map[2], 20);
  EXPECT_EQ(map[3], 30);
}

TEST(s21_MapTest, InsertManyEmpty) {
  s21::s21_map<int, int> map;

  // Вставка без аргументов
  auto results = map.insert_many();

  EXPECT_TRUE(map.empty());
  EXPECT_TRUE(results.empty());
}

TEST(s21_MapTest, InsertManyMixedTypes) {
  s21::s21_map<int, std::string> map;

  // Проверка с разными конвертируемыми типами
  auto results = map.insert_many(std::pair<const int, const char*>(1, "one"),
                                 std::make_pair(2, std::string("two")));

  EXPECT_EQ(map.size(), 2);
  EXPECT_TRUE(results[0].second);
  EXPECT_TRUE(results[1].second);
  EXPECT_EQ(map[1], "one");
  EXPECT_EQ(map[2], "two");
}

TEST(s21_MapTest, InsertManyExceptionSafety) {
  s21::s21_map<int, std::string> map = {{1, "one"}};

  // Проверка гарантии при исключении
  try {
    auto results =
        map.insert_many(std::make_pair(2, "two"),
                        std::make_pair(1, "one"),  // Дубликат - безопасно
                        std::make_pair(3, "three"));
  } catch (...) {
    // Проверяем, что состояние не изменилось
    EXPECT_EQ(map.size(), 1);
    EXPECT_EQ(map[1], "one");
  }
}