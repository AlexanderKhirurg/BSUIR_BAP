#include "counter.h"

int CountAboveMean(const int* values, int size) {
  if (size <= 0) {
    return 0;
  }

  double sum = 0.0;
  for (int i = 0; i < size; ++i) {
    sum += values[i];
  }

  const double mean_value = sum / size;

  int count = 0;
  for (int i = 0; i < size; ++i) {
    if (values[i] > mean_value) {
      ++count;
    }
  }

  return count;
}