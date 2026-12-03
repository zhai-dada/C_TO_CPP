#include <functional>
#include <vector>

#include "lesson_check.h"

std::function<int(int)> make_adder(int n) {
  return [n](int x) { return x + n; };
}

int apply_fn(int x, const std::function<int(int)>& fn) { return fn(x); }

int fold(const std::vector<int>& v, int init,
         const std::function<int(int, int)>& op) {
  int acc = init;
  for (int x : v) acc = op(acc, x);
  return acc;
}

std::vector<int> filter(const std::vector<int>& v,
                        const std::function<bool(int)>& pred) {
  std::vector<int> out;
  for (int x : v) {
    if (pred(x)) out.push_back(x);
  }
  return out;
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
