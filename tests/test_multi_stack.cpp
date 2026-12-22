// Copyright 2026 Kutyaev Egor
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <vector>

#include "../lib_multi_stack/multi_stack.h"

TEST(MultiStack, RejectsZeroStacks) {
  EXPECT_THROW(MultiStack<int> ms(0, 10), std::invalid_argument);
}

TEST(MultiStack, SplitsMemoryEvenlyAtStart) {
  MultiStack<int> ms(3, 14);
  EXPECT_EQ(ms.stack_count(), 3u);
  EXPECT_EQ(ms.capacity(0), 5u);
  EXPECT_EQ(ms.capacity(1), 5u);
  EXPECT_EQ(ms.capacity(2), 4u);
  EXPECT_TRUE(ms.is_empty(0));
}

TEST(MultiStack, StacksAreIndependentLifo) {
  MultiStack<int> ms(2, 6);
  ms.push(0, 1);
  ms.push(1, 10);
  ms.push(0, 2);
  ms.push(1, 20);
  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_EQ(ms.top(0), 2);
  EXPECT_EQ(ms.top(1), 20);
  EXPECT_EQ(ms.pop(0), 2);
  EXPECT_EQ(ms.pop(0), 1);
  EXPECT_TRUE(ms.is_empty(0));
  EXPECT_EQ(ms.pop(1), 20);
  EXPECT_EQ(ms.pop(1), 10);
}

TEST(MultiStack, TopCanChangeElement) {
  MultiStack<int> ms(2, 4);
  ms.push(1, 5);
  ms.top(1) = 7;
  EXPECT_EQ(ms.pop(1), 7);
}

TEST(MultiStack, ThrowsOnWrongIndexAndEmptyStack) {
  MultiStack<int> ms(2, 4);
  EXPECT_THROW(ms.push(2, 1), std::out_of_range);
  EXPECT_THROW(ms.pop(2), std::out_of_range);
  EXPECT_THROW(ms.top(5), std::out_of_range);
  EXPECT_THROW(ms.size(2), std::out_of_range);
  EXPECT_THROW(ms.pop(0), std::out_of_range);
  EXPECT_THROW(ms.top(1), std::out_of_range);
}

TEST(MultiStack, RepackScenarioFromDescription) {
  MultiStack<int> ms(3, 14);
  ms.push(0, 3);
  ms.push(0, 7);
  ms.push(2, 4);
  ms.push(2, 9);
  ms.push(2, 8);
  ms.push(2, 4);
  EXPECT_EQ(ms.capacity(0), 5u);
  EXPECT_EQ(ms.capacity(1), 5u);
  EXPECT_EQ(ms.capacity(2), 4u);

  EXPECT_EQ(ms.pop(0), 7);
  ms.push(0, 4);
  EXPECT_EQ(ms.top(0), 4);
  ms.push(2, 5);
  EXPECT_EQ(ms.capacity(0), 4u);
  EXPECT_EQ(ms.capacity(1), 1u);
  EXPECT_EQ(ms.capacity(2), 9u);

  EXPECT_EQ(ms.size(0), 2u);
  EXPECT_TRUE(ms.is_empty(1));
  EXPECT_EQ(ms.size(2), 5u);
  EXPECT_EQ(ms.pop(0), 4);
  EXPECT_EQ(ms.pop(0), 3);
  const int expected[] = {5, 4, 8, 9, 4};
  for (int val : expected) {
    EXPECT_EQ(ms.pop(2), val);
  }
}

TEST(MultiStack, GrowingStackTakesFreeSpaceOfOthers) {
  MultiStack<int> ms(3, 12);
  for (int i = 0; i < 12; ++i) {
    ms.push(1, i);
  }
  EXPECT_EQ(ms.size(1), 12u);
  for (int i = 11; i >= 0; --i) {
    ASSERT_EQ(ms.pop(1), i);
  }
}

TEST(MultiStack, ThrowsWhenAllMemoryIsUsed) {
  MultiStack<int> ms(3, 6);
  for (int i = 0; i < 6; ++i) {
    ms.push(i % 3, i);
  }
  EXPECT_THROW(ms.push(0, 100), std::out_of_range);
  EXPECT_THROW(ms.push(2, 100), std::out_of_range);
  ms.pop(0);
  ms.push(2, 100);
  EXPECT_EQ(ms.top(2), 100);
}

TEST(MultiStack, WorksWhenThereIsLessMemoryThanStacks) {
  MultiStack<int> ms(4, 2);
  ms.push(3, 1);
  ms.push(0, 2);
  EXPECT_THROW(ms.push(1, 3), std::out_of_range);
  EXPECT_EQ(ms.pop(3), 1);
  ms.push(1, 3);
  EXPECT_EQ(ms.pop(1), 3);
  EXPECT_EQ(ms.pop(0), 2);
}

TEST(MultiStack, CopyIsIndependent) {
  MultiStack<int> ms(2, 6);
  ms.push(0, 1);
  ms.push(1, 2);
  MultiStack<int> copy(ms);
  MultiStack<int> other(1, 1);
  other = ms;
  ms.pop(0);
  ms.push(1, 3);
  EXPECT_EQ(copy.pop(0), 1);
  EXPECT_EQ(other.pop(0), 1);
  EXPECT_EQ(other.pop(1), 2);
  EXPECT_EQ(copy.size(1), 1u);
}

template <class T, class Make>
static void stress(size_t stacks, size_t memory, int steps, Make make) {
  MultiStack<T> ms(stacks, memory);
  std::vector<std::vector<T>> model(stacks);
  uint32_t seed = 12345;
  auto next = [&seed]() {
    seed = seed * 1664525u + 1013904223u;
    return seed >> 8;
  };
  for (int step = 0; step < steps; ++step) {
    size_t s = next() % stacks;
    size_t used = 0;
    for (const auto& m : model) {
      used += m.size();
    }
    if (next() % 100 < 55) {
      T val = make(step);
      if (used == memory) {
        ASSERT_THROW(ms.push(s, val), std::out_of_range);
      } else {
        ms.push(s, val);
        model[s].push_back(val);
      }
    } else if (model[s].empty()) {
      ASSERT_THROW(ms.pop(s), std::out_of_range);
    } else {
      ASSERT_EQ(ms.pop(s), model[s].back());
      model[s].pop_back();
    }
    for (size_t i = 0; i < stacks; ++i) {
      ASSERT_EQ(ms.size(i), model[i].size());
      if (!model[i].empty()) {
        ASSERT_EQ(ms.top(i), model[i].back());
      }
    }
  }
}

TEST(MultiStack, RandomOperationsWithInts) {
  stress<int>(5, 23, 20000, [](int i) { return i; });
  stress<int>(2, 3, 5000, [](int i) { return i; });
}

TEST(MultiStack, RandomOperationsWithStrings) {
  stress<std::string>(4, 17, 10000,
                      [](int i) { return "value #" + std::to_string(i); });
}
