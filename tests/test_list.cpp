// Copyright 2026 Kutyaev Egor
#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>
#include <vector>

#include "../lib_list/list.h"

static std::vector<int> to_vector(const List<int>& list) {
  std::vector<int> result;
  for (const int& val : list) {
    result.push_back(val);
  }
  return result;
}

TEST(List, StartsEmpty) {
  List<int> list;
  EXPECT_TRUE(list.is_empty());
  EXPECT_EQ(list.size(), 0u);
  EXPECT_TRUE(list.begin() == list.end());
}

TEST(List, PushAndPopBothEnds) {
  List<int> list;
  list.push_back(2);
  list.push_front(1);
  list.push_back(3);
  EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2, 3}));
  list.pop_back();
  EXPECT_EQ(list.back(), 2);
  list.pop_front();
  EXPECT_EQ(list.front(), 2);
  list.pop_back();
  EXPECT_TRUE(list.is_empty());
  list.push_back(7);
  EXPECT_EQ(list.front(), 7);
  EXPECT_EQ(list.back(), 7);
}

TEST(List, ThrowsOnEmpty) {
  List<int> list;
  EXPECT_THROW(list.pop_front(), std::out_of_range);
  EXPECT_THROW(list.pop_back(), std::out_of_range);
  EXPECT_THROW(list.front(), std::out_of_range);
  EXPECT_THROW(list.back(), std::out_of_range);
}

TEST(List, InsertAndEraseKeepTail) {
  List<int> list;
  list.push_back(1);
  list.insert_after(list.begin(), 3);
  list.insert_after(list.begin(), 2);
  EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2, 3}));
  EXPECT_EQ(list.back(), 3);
  list.erase_after(list.begin() + 1);
  EXPECT_EQ(list.back(), 2);
  list.push_back(4);
  EXPECT_EQ(to_vector(list), (std::vector<int>{1, 2, 4}));
  EXPECT_THROW(list.insert_after(list.end(), 5), std::out_of_range);
  EXPECT_THROW(list.erase_after(list.find(4)), std::out_of_range);
}

TEST(List, IteratorOperations) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  list.push_back(3);

  List<int>::iterator it = list.begin();
  *it = 10;
  EXPECT_EQ(list.front(), 10);
  EXPECT_EQ(*it++, 10);
  EXPECT_EQ(*it, 2);
  EXPECT_EQ(*++it, 3);

  it = list.begin();
  EXPECT_TRUE(it == list.begin());
  EXPECT_TRUE(it != list.end());
  EXPECT_EQ(*(it + 2), 3);
  EXPECT_EQ(*it, 10);
  it += 1;
  EXPECT_EQ(*it, 2);
  EXPECT_TRUE(it + 100 == list.end());
}

TEST(List, CopyAndAssignmentAreDeep) {
  List<int> list;
  list.push_back(1);
  list.push_back(2);
  List<int> copy(list);
  List<int> other;
  other.push_back(9);
  other = list;
  *list.begin() = 100;
  EXPECT_EQ(to_vector(copy), (std::vector<int>{1, 2}));
  EXPECT_EQ(to_vector(other), (std::vector<int>{1, 2}));
  List<int>& ref = other;
  other = ref;
  other.push_back(3);
  EXPECT_EQ(to_vector(other), (std::vector<int>{1, 2, 3}));
}
