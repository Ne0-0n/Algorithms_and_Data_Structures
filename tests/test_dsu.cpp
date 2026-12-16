// Copyright 2026 Kutyaev Egor
#include <gtest/gtest.h>

#include <stdexcept>

#include "../lib_DSU/DSU.h"

TEST(DSU, EveryElementIsItsOwnRootAtStart) {
  DSU dsu(5);
  for (unsigned int i = 0; i < 5; ++i) {
    EXPECT_EQ(dsu.find(i), i);
  }
}

TEST(DSU, JoinUnitesTwoElements) {
  DSU dsu(3);
  dsu.join(0, 1);
  EXPECT_EQ(dsu.find(0), dsu.find(1));
  EXPECT_NE(dsu.find(0), dsu.find(2));
}

TEST(DSU, JoinIsTransitive) {
  DSU dsu(4);
  dsu.join(0, 1);
  dsu.join(1, 2);
  EXPECT_EQ(dsu.find(0), dsu.find(2));
  EXPECT_NE(dsu.find(0), dsu.find(3));
}

TEST(DSU, RepeatedJoinDoesNotBreakSets) {
  DSU dsu(3);
  dsu.join(0, 1);
  dsu.join(0, 1);
  dsu.join(1, 0);
  dsu.join(2, 2);
  EXPECT_EQ(dsu.find(0), dsu.find(1));
  EXPECT_NE(dsu.find(0), dsu.find(2));
}

TEST(DSU, JoinsSmallerTreeIntoBigger) {
  DSU dsu(3);
  dsu.join(0, 1);
  unsigned int root = dsu.find(0);
  dsu.join(2, 0);
  EXPECT_EQ(dsu.find(2), root);
}

TEST(DSU, JoinsTwoGroups) {
  DSU dsu(6);
  dsu.join(0, 1);
  dsu.join(2, 3);
  dsu.join(1, 3);
  EXPECT_EQ(dsu.find(0), dsu.find(2));
  EXPECT_NE(dsu.find(0), dsu.find(4));
  EXPECT_NE(dsu.find(4), dsu.find(5));
}

TEST(DSU, LongChainEndsInOneSet) {
  const unsigned int n = 10000;
  DSU dsu(n);
  for (unsigned int i = 1; i < n; ++i) {
    dsu.join(i - 1, i);
  }
  unsigned int root = dsu.find(0);
  for (unsigned int i = 0; i < n; ++i) {
    ASSERT_EQ(dsu.find(i), root);
  }
}

TEST(DSU, ThrowsOnOutOfRange) {
  DSU dsu(3);
  EXPECT_THROW(dsu.find(3), std::out_of_range);
  EXPECT_THROW(dsu.join(0, 10), std::out_of_range);
}
