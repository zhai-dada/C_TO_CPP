#include <cstddef>
#include <vector>

#include "lesson_check.h"

std::vector<int> make_range(int n) {
  std::vector<int> v{};
  v.reserve(static_cast<std::size_t>(n));
  for (int i = 0; i < n; ++i) v.push_back(i);
  return v;
}

double half(int x) {
  auto value = x / 2.0;
  return value;
}

int pick(int*) { return 1; }
int pick(int) { return 2; }

std::size_t element_type_size(const std::vector<int>& v) {
  decltype(v.size()) n = v.size();
  return sizeof(n);
}

int main() {
  auto r = make_range(4);
  CHECK_EQ(r.size(), 4u);
  CHECK_EQ(r[0], 0);
  CHECK_EQ(r[3], 3);

  CHECK_NEAR(half(7), 3.5, 1e-9);
  CHECK_EQ(pick(nullptr), 1);
  CHECK_EQ(pick(5), 2);
  CHECK_EQ(element_type_size(r), sizeof(std::size_t));

  CHECK_REPORT();
}
