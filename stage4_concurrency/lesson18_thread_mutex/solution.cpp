#include <mutex>
#include <thread>
#include <vector>

#include "lesson_check.h"

int partial_sum(int begin, int end) {
  int total = 0;
  for (int i = begin; i < end; ++i) total += i;
  return total;
}

int parallel_sum(int n, int nthreads) {
  if (nthreads < 1) nthreads = 1;
  std::vector<std::thread> pool;
  std::mutex m;
  int total = 0;
  for (int t = 0; t < nthreads; ++t) {
    const int begin = n * t / nthreads;
    const int end = n * (t + 1) / nthreads;
    pool.emplace_back([&, begin, end] {
      const int partial = partial_sum(begin, end);
      std::lock_guard<std::mutex> lock(m);
      total += partial;
    });
  }
  for (auto& th : pool) th.join();
  return total;
}

void scoped_lock_two(std::mutex& a, std::mutex& b, int& v) {
  std::scoped_lock lock(a, b);
  ++v;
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
