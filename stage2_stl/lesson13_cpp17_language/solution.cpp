#include <type_traits>
#include <utility>
#include <vector>

#include "lesson_check.h"

inline constexpr int kMagic = 42;

struct NoMove {
  explicit NoMove(int v) : value(v) {}
  NoMove(const NoMove&) = delete;
  NoMove(NoMove&&) = delete;
  int value;
};

std::pair<int, int> min_max(const std::vector<int>& v) {
  if (v.empty()) return {0, 0};
  int lo = v[0], hi = v[0];
  for (int x : v) {
    if (x < lo) lo = x;
    if (x > hi) hi = x;
  }
  return {lo, hi};
}

NoMove make_no_move(int v) { return NoMove(v); }

[[nodiscard]] int twice(int x) { return x * 2; }

int main() {
  std::vector<int> v{3, 1, 4, 1, 5};
  auto [lo, hi] = min_max(v);
  CHECK_EQ(lo, 1);
  CHECK_EQ(hi, 5);

  auto obj = make_no_move(9);
  CHECK_EQ(obj.value, 9);
  CHECK_EQ(twice(21), 42);
  CHECK_EQ(kMagic, 42);

  static_assert(!std::is_copy_constructible_v<NoMove>);
  static_assert(!std::is_move_constructible_v<NoMove>);
  CHECK_REPORT();
}
