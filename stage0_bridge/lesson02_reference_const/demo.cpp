#include <iostream>
#include <stdexcept>
#include <vector>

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

constexpr int square(int x) {
  return x * x;
}
static_assert(square(5) == 25, "constexpr 必须能在编译期求值");

int main() {
  int n = 41;
  increment(n);
  std::cout << "increment -> " << n << '\n';

  std::vector<int> v{1, 2, 3, 4};
  std::cout << "sum -> " << sum(v) << '\n';
  std::cout << "max -> " << max_element(v) << '\n';

  int arr[]{2, 4, 6};
  std::cout << "square(5) -> " << square(5) << '\n';
  (void)arr;
  return 0;
}
