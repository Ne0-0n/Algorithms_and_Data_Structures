// Copyright 2026 Kutyaev Egor
#include <gtest/gtest.h>

#include <algorithm>
#include <stdexcept>

#include "../lib_stack_queue/stack_queue.h"

TEST(StackQueue, StartsEmptyAndRejectsZeroSize) {
  TStackQueue<int> sq(3);
  EXPECT_TRUE(sq.is_empty());
  EXPECT_EQ(sq.size(), 0u);
  EXPECT_THROW(TStackQueue<int> bad(0), std::invalid_argument);
}

TEST(StackQueue, TakesFromBothEnds) {
  TStackQueue<int> sq(3);
  sq.push(1);
  sq.push(2);
  sq.push(3);
  EXPECT_EQ(sq.front(), 1);
  EXPECT_EQ(sq.back(), 3);
  EXPECT_EQ(sq.pop_front(), 1);
  EXPECT_EQ(sq.pop_back(), 3);
  EXPECT_EQ(sq.pop_back(), 2);
  EXPECT_TRUE(sq.is_empty());
}

TEST(StackQueue, WrapsAroundBuffer) {
  TStackQueue<int> sq(3);
  sq.push(1);
  sq.push(2);
  sq.push(3);
  EXPECT_EQ(sq.pop_front(), 1);
  sq.push(4);
  EXPECT_TRUE(sq.is_full());
  EXPECT_EQ(sq.pop_back(), 4);
  EXPECT_EQ(sq.pop_front(), 2);
  EXPECT_EQ(sq.pop_front(), 3);
}

TEST(StackQueue, ThrowsOnOverflowAndEmpty) {
  TStackQueue<int> sq(1);
  EXPECT_THROW(sq.pop_front(), std::out_of_range);
  EXPECT_THROW(sq.pop_back(), std::out_of_range);
  EXPECT_THROW(sq.front(), std::out_of_range);
  EXPECT_THROW(sq.back(), std::out_of_range);
  sq.push(1);
  EXPECT_THROW(sq.push(2), std::out_of_range);
}

TEST(StackQueue, CopyAndAssignmentAreDeep) {
  TStackQueue<int> sq(3);
  sq.push(1);
  sq.push(2);
  TStackQueue<int> copy(sq);
  TStackQueue<int> other(1);
  other = sq;
  sq.front() = 100;
  EXPECT_EQ(copy.pop_front(), 1);
  EXPECT_EQ(other.pop_front(), 1);
  other.push(3);
  other.push(4);
  EXPECT_TRUE(other.is_full());
}
