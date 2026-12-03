#include <mutex>
#include <thread>
#include <vector>

#include "lesson_check.h"

// TODO 1：求 [begin,end) 整数和
int partial_sum(int begin, int end) {
  (void)begin;
  (void)end;
  return 0;
}

// TODO 2：开 nthreads 个线程并行求和，用 lock_guard 保护 total
int parallel_sum(int n, int nthreads) {
  (void)n;
  (void)nthreads;
  return 0;
}

// TODO 3：用 scoped_lock 同时锁 a、b，再把 v 加 1
void scoped_lock_two(std::mutex& a, std::mutex& b, int& v) {
  (void)a;
  (void)b;
  (void)v;
}

int main() {
  CHECK_EQ(partial_sum(1, 5), 10);
  CHECK_EQ(parallel_sum(100, 4), 4950);
  CHECK_EQ(parallel_sum(10, 1), 45);

  std::mutex a, b;
  int v = 0;
  scoped_lock_two(a, b, v);
  CHECK_EQ(v, 1);

  CHECK_REPORT();
}
