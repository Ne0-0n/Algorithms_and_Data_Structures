// Copyright 2026 Kutyaev Egor
#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_queue_on_list/queue_on_list.h"

TEST(QueueOnList, ThrowsOnEmpty) {
  TQueueOnList<int> x;
  EXPECT_TRUE(x.is_empty());
  EXPECT_THROW(x.pop(), std::out_of_range);
  EXPECT_THROW(x.front(), std::out_of_range);
}

TEST(QueueOnList, KeepsOrder) {
  TQueueOnList<int> x;
  x.push(1);
  x.push(2);
  EXPECT_EQ(x.size(), 2u);
  EXPECT_EQ(x.front(), 1);
  EXPECT_EQ(x.back(), 2);
  EXPECT_THROW(TQueueOnList<int>().back(), std::out_of_range);
  EXPECT_EQ(x.pop(), 1);
  EXPECT_EQ(x.pop(), 2);
  EXPECT_TRUE(x.is_empty());
  x.push(3);
  EXPECT_EQ(x.pop(), 3);
}

TEST(QueueOnList, CopyAndAssignmentAreDeep) {
  TQueueOnList<int> x;
  x.push(1);
  x.push(2);
  TQueueOnList<int> copy(x);
  TQueueOnList<int> other;
  other = x;
  x.pop();
  x.pop();
  EXPECT_EQ(copy.size(), 2u);
  EXPECT_EQ(copy.pop(), 1);
  EXPECT_EQ(other.pop(), 1);
}
