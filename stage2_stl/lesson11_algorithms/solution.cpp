#include <algorithm>
#include <functional>
#include <numeric>
#include <vector>

#include "lesson_check.h"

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
  CHECK_EQ(count_positive(v), 2);
  CHECK_EQ(product_all(v), 24);
  CHECK(contains(v, 4));
  CHECK(!contains(v, 99));

  auto sq = squared(std::vector<int>{2, 3, 4});
  CHECK_EQ(sq.size(), 3u);
  CHECK_EQ(sq[2], 16);

  sort_desc(v);
  CHECK_EQ(v[0], 4);
  CHECK_EQ(v[3], -3);

  CHECK_REPORT();
}
