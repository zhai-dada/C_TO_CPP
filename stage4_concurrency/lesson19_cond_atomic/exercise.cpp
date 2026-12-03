#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

#include "lesson_check.h"

// TODO 1：n 个线程各对 counter 加 times 次（relaxed 即可）
void atomic_increment_many(std::atomic<int>& counter, int times, int nthreads) {
  (void)counter;
  (void)times;
  (void)nthreads;
}

// TODO 2：生产者放 1..n，消费者用条件变量取出求和
int produce_consume(int n) {
  (void)n;
  return 0;
}

int main() {
  std::atomic<int> counter{0};
  atomic_increment_many(counter, 1000, 4);
  CHECK_EQ(counter.load(), 4000);

  CHECK_EQ(produce_consume(10), 55);
  CHECK_EQ(produce_consume(1), 1);

  CHECK_REPORT();
}
