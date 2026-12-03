#include <functional>
#include <vector>

#include "lesson_check.h"

// TODO 1：值捕获 n，返回 x + n
std::function<int(int)> make_adder(int n) {
  (void)n;
  return [](int x) { return x; };
}

// TODO 2：调用 fn(x)
int apply_fn(int x, const std::function<int(int)>& fn) {
  (void)x;
  (void)fn;
  return 0;
}

// TODO 3：用 op 把 v 折叠到 init 上
int fold(const std::vector<int>& v, int init,
         const std::function<int(int, int)>& op) {
  (void)v;
  (void)init;
  (void)op;
  return 0;
}

// TODO 4：保留 pred(x) 为真的元素
std::vector<int> filter(const std::vector<int>& v,
                        const std::function<bool(int)>& pred) {
  (void)v;
  (void)pred;
  return {};
}

int main() {
  auto add5 = make_adder(5);
  CHECK_EQ(apply_fn(3, add5), 8);
  CHECK_EQ(apply_fn(4, [](int x) { return x * x; }), 16);

  std::vector<int> nums{1, 2, 3};
  auto sum_op = [](int a, int b) { return a + b; };
  CHECK_EQ(fold(nums, 0, sum_op), 6);

  auto evens = filter(std::vector<int>{1, 2, 3, 4},
                      [](int x) { return x % 2 == 0; });
  CHECK_EQ(evens.size(), 2u);
  CHECK_EQ(evens[0], 2);
  CHECK_EQ(evens[1], 4);

  CHECK_REPORT();
}
