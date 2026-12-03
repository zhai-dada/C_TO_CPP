#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

#include "lesson_check.h"

void atomic_increment_many(std::atomic<int>& counter, int times, int nthreads) {
  std::vector<std::thread> pool;
  for (int t = 0; t < nthreads; ++t) {
    pool.emplace_back([&] {
      for (int i = 0; i < times; ++i) {
        counter.fetch_add(1, std::memory_order_relaxed);
      }
    });
  }
  for (auto& th : pool) th.join();
}

int produce_consume(int n) {
  std::mutex m;
  std::condition_variable cv;
  std::queue<int> q;
  bool done = false;

  std::thread producer([&] {
    for (int i = 1; i <= n; ++i) {
      {
        std::lock_guard<std::mutex> lk(m);
        q.push(i);
      }
      cv.notify_one();
    }
    {
      std::lock_guard<std::mutex> lk(m);
      done = true;
    }
    cv.notify_one();
  });

  int total = 0;
  for (;;) {
    std::unique_lock<std::mutex> lk(m);
    cv.wait(lk, [&] { return done || !q.empty(); });
    if (!q.empty()) {
      total += q.front();
      q.pop();
      continue;
    }
    if (done) break;
  }
  producer.join();
  return total;
}

int main() {
  std::atomic<int> counter{0};
  atomic_increment_many(counter, 1000, 4);
  CHECK_EQ(counter.load(), 4000);

  CHECK_EQ(produce_consume(10), 55);
  CHECK_EQ(produce_consume(1), 1);

  CHECK_REPORT();
}
