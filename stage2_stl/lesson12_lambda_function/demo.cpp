#include <functional>
#include <iostream>
#include <vector>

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
  std::cout << "add5(3) = " << apply_fn(3, add5) << '\n';
  std::cout << "fold sum = " << fold(std::vector<int>{1, 2, 3}, 0,
                                     [](int a, int b) { return a + b; })
            << '\n';

  auto evens = filter(std::vector<int>{1, 2, 3, 4},
                      [](int x) { return x % 2 == 0; });
  for (int x : evens) std::cout << x << ' ';
  std::cout << '\n';
  return 0;
}
