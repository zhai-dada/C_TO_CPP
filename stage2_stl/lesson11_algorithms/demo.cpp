#include <algorithm>
#include <functional>
#include <iostream>
#include <numeric>
#include <vector>

int count_positive(const std::vector<int>& v) {
  return static_cast<int>(std::count_if(v.begin(), v.end(),
                                        [](int x) { return x > 0; }));
}

void sort_desc(std::vector<int>& v) {
  std::sort(v.begin(), v.end(), std::greater<int>{});
}

int product_all(const std::vector<int>& v) {
  return std::accumulate(v.begin(), v.end(), 1, std::multiplies<int>{});
}

std::vector<int> squared(const std::vector<int>& v) {
  std::vector<int> out(v.size());
  std::transform(v.begin(), v.end(), out.begin(),
                 [](int x) { return x * x; });
  return out;
}

bool contains(const std::vector<int>& v, int x) {
  return std::find(v.begin(), v.end(), x) != v.end();
}

int main() {
  std::vector<int> v{-1, 2, -3, 4};
  std::cout << "positive = " << count_positive(v) << '\n';
  std::cout << "product = " << product_all(v) << '\n';
  std::cout << "contains(4) = " << contains(v, 4) << '\n';

  sort_desc(v);
  for (int x : v) std::cout << x << ' ';
  std::cout << '\n';

  for (int x : squared({1, 2, 3})) std::cout << x << ' ';
  std::cout << '\n';
  return 0;
}
