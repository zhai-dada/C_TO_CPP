#include <cstddef>
#include <stdexcept>
#include <vector>

#include "lesson_check.h"

void increment(int& x) {
  ++x;
}

int sum(const std::vector<int>& v) {
  int total = 0;
  for (int x : v) total += x;
  return total;
}

const int& max_element(const std::vector<int>& v) {
  if (v.empty()) throw std::invalid_argument("空容器");
  const int* best = &v[0];
  for (const int& x : v) {
    if (x > *best) best = &x;
  }
  return *best;
}

int sum_pointer(const int* p, std::size_t n) {
  int total = 0;
  for (std::size_t i = 0; i < n; ++i) total += p[i];
  return total;
}

constexpr int square(int x) {
  return x * x;
}

int main() {
  int n = 41;
  increment(n);
  CHECK_EQ(n, 42);

  std::vector<int> v{1, 2, 3, 4};
  CHECK_EQ(sum(v), 10);
  CHECK_EQ(max_element(v), 4);

  int arr[]{2, 4, 6};
  CHECK_EQ(sum_pointer(arr, 3), 12);
  CHECK_EQ(square(5), 25);

  CHECK_REPORT();
}
