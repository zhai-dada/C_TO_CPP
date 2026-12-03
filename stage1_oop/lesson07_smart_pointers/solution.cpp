#include <cstddef>
#include <memory>

#include "lesson_check.h"

std::unique_ptr<int> make_int(int v) { return std::make_unique<int>(v); }
std::shared_ptr<int> make_shared_int(int v) { return std::make_shared<int>(v); }

int read_weak(const std::weak_ptr<int>& w) {
  if (auto locked = w.lock()) return *locked;
  return -1;
}

std::unique_ptr<int[]> make_array(std::size_t n, int value) {
  auto a = std::make_unique<int[]>(n);
  for (std::size_t i = 0; i < n; ++i) a[i] = value;
  return a;
}

int sum_array(const std::unique_ptr<int[]>& a, std::size_t n) {
  int total = 0;
  for (std::size_t i = 0; i < n; ++i) total += a[i];
  return total;
}

int main() {
  auto p = make_int(42);
  CHECK(p != nullptr);
  CHECK_EQ(*p, 42);

  auto s = make_shared_int(7);
  std::weak_ptr<int> w = s;
  CHECK_EQ(s.use_count(), 1L);
  CHECK_EQ(read_weak(w), 7);
  s.reset();
  CHECK_EQ(read_weak(w), -1);

  auto a = make_array(3, 5);
  CHECK(a != nullptr);
  CHECK_EQ(sum_array(a, 3), 15);

  CHECK_REPORT();
}
