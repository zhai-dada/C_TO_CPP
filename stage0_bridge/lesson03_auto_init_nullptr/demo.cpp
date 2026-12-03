#include <cstddef>
#include <iostream>
#include <type_traits>
#include <vector>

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
  std::cout << "range:";
  for (int x : r) std::cout << ' ' << x;
  std::cout << '\n';

  std::cout << "half(7) = " << half(7) << '\n';
  std::cout << "pick(nullptr) = " << pick(nullptr) << '\n';
  std::cout << "pick(5) = " << pick(5) << '\n';
  std::cout << "sizeof(decltype(v.size())) = " << element_type_size(r) << '\n';

  static_assert(std::is_same_v<decltype(half(1)), double>);
  return 0;
}
