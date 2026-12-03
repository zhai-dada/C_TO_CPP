#include <cstddef>
#include <memory>
#include <string>
#include <tuple>
#include <type_traits>
#include <utility>

#include "lesson_check.h"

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
  CHECK_EQ(sum_all(1, 2, 3, 4), 10);
  CHECK_NEAR(sum_all(1.5, 2.5), 4.0, 1e-9);
  CHECK_EQ(count_args(1, 2, 3, 4, 5), 5u);

  auto p = std::pair{1, 2.5};
  static_assert(std::is_same_v<decltype(p), std::pair<int, double>>);
  CHECK_EQ(p.first, 1);

  auto s = make_unique_emu<std::string>(3, 'x');
  CHECK(s != nullptr);
  CHECK_EQ(*s, std::string("xxx"));

  CHECK_EQ(apply_sum(std::make_tuple(1, 2, 3)), 6);
  CHECK_REPORT();
}
