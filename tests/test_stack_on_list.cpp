// Copyright 2026 Kutyaev Egor
#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_stack_on_list/stack_on_list.h"

TEST(StackOnList, ThrowsOnEmpty) {
  TStackOnList<int> x;
  EXPECT_TRUE(x.is_empty());
  EXPECT_THROW(x.pop(), std::out_of_range);
  EXPECT_THROW(x.top(), std::out_of_range);
}

TEST(StackOnList, KeepsOrder) {
  TStackOnList<int> x;
  x.push(1);
  x.push(2);
  EXPECT_EQ(x.size(), 2u);
  EXPECT_EQ(x.top(), 2);
  EXPECT_EQ(x.pop(), 2);
  EXPECT_EQ(x.pop(), 1);
  EXPECT_TRUE(x.is_empty());
  x.push(3);
  EXPECT_EQ(x.pop(), 3);
}

TEST(StackOnList, CopyAndAssignmentAreDeep) {
  TStackOnList<int> x;
  x.push(1);
  x.push(2);
  TStackOnList<int> copy(x);
  TStackOnList<int> other;
  other = x;
  x.pop();
  x.pop();
  EXPECT_EQ(copy.size(), 2u);
  EXPECT_EQ(copy.pop(), 2);
  EXPECT_EQ(other.pop(), 2);
}
