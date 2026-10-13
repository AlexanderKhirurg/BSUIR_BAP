#include <gtest/gtest.h>
#include "counter.h"

TEST(CountAboveMeanTest, OneToTen) {
  const int values[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  EXPECT_EQ(CountAboveMean(values, 10), 5);
}

TEST(CountAboveMeanTest, AllEqual) {
  const int values[] = {5, 5, 5, 5, 5};
  EXPECT_EQ(CountAboveMean(values, 5), 0);
}

TEST(CountAboveMeanTest, NegativeAndZero) {
  const int values[] = {-3, -2, -1, 0, 1};
  EXPECT_EQ(CountAboveMean(values, 5), 2);
}

TEST(CountAboveMeanTest, SingleElement) {
  const int values[] = {7};
  EXPECT_EQ(CountAboveMean(values, 1), 0);
}

// Среднее -7/3 = -2.33. Больше него два элемента (-2 и -2).
// При целочисленном делении среднее станет -2, и ответ будет 0.
TEST(CountAboveMeanTest, FractionalNegativeMean) {
  const int values[] = {-2, -2, -3};
  EXPECT_EQ(CountAboveMean(values, 3), 2);
}

