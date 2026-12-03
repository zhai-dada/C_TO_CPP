#include <cstddef>
#include <iostream>
#include <memory>
#include <string>
#include <tuple>
#include <utility>

template <typename... Ts>
auto sum_all(Ts... values) {
  return (values + ...);
}

template <typename... Ts>
constexpr std::size_t count_args(Ts...) {
  return sizeof...(Ts);
}

template <typename T, typename... Args>
std::unique_ptr<T> make_unique_emu(Args&&... args) {
  return std::unique_ptr<T>(new T(std::forward<Args>(args)...));
}

int apply_sum(const std::tuple<int, int, int>& t) {
  return std::apply([](int a, int b, int c) { return a + b + c; }, t);
}

int main() {
  std::cout << "sum = " << sum_all(1, 2, 3, 4) << '\n';
  std::cout << "count = " << count_args(1, 2, 3, 4, 5) << '\n';

  auto p = std::pair{1, 2.5};  // CTAD
  std::cout << "pair = " << p.first << ", " << p.second << '\n';

  auto s = make_unique_emu<std::string>(3, 'x');
  std::cout << "string = " << *s << '\n';
  std::cout << "apply_sum = " << apply_sum(std::make_tuple(1, 2, 3)) << '\n';
  return 0;
}
