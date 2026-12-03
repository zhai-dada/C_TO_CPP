#include <atomic>
#include <future>
#include <mutex>
#include <shared_mutex>

#include "lesson_check.h"

// TODO 1：用 async + get 返回 a+b
int async_add(int a, int b) {
  (void)a;
  (void)b;
  return 0;
}

// TODO 2：多个 future 并行求和
int parallel_sum_async(int n, int chunks) {
  (void)n;
  (void)chunks;
  return 0;
}

// TODO 3：两次 relaxed fetch_add，最后 acquire load
int relaxed_counter() { return 0; }

// TODO 4：共享读
int shared_read_value(std::shared_mutex& m, int& value) {
  (void)m;
  (void)value;
  return 0;
}

// TODO 5：独占写
void exclusive_write(std::shared_mutex& m, int& value, int v) {
  (void)m;
  (void)value;
  (void)v;
}

int main() {
  CHECK_EQ(async_add(2, 3), 5);
  CHECK_EQ(parallel_sum_async(100, 4), 4950);
  CHECK_EQ(relaxed_counter(), 3);

  std::shared_mutex m;
  int value = 1;
  CHECK_EQ(shared_read_value(m, value), 1);
  exclusive_write(m, value, 9);
  CHECK_EQ(shared_read_value(m, value), 9);

  CHECK_REPORT();
}
