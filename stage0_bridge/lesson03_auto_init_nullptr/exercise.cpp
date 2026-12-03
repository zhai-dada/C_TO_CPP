#include <cstddef>
#include <vector>

#include "lesson_check.h"

// TODO 1：用 {} 统一初始化 + reserve/push_back 构造 {0..n-1}
std::vector<int> make_range(int n) {
  (void)n;
  return {};
}

// TODO 2：用 auto 局部变量实现 x / 2.0
double half(int x) {
  (void)x;
  return 0.0;
}

// TODO 3：nullptr 应命中 int* 重载，返回 1
int pick(int*) {
  return 0;
}
// TODO 4：整数重载返回 2
int pick(int) {
  return 0;
}

// TODO 5：用 decltype(v.size()) 声明 n，返回 sizeof(n)
std::size_t element_type_size(const std::vector<int>& v) {
  (void)v;
  return 0;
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
