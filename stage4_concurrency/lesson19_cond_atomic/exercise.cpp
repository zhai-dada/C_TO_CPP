#include <atomic>
#include <condition_variable>
#include <mutex>
#include <queue>
#include <thread>
#include <vector>

#include "lesson_check.h"

// TODO 1：n 个线程各对 counter 加 times 次（relaxed 即可）
void atomic_increment_many(std::atomic<int> &counter, int times, int nthreads)
{
	std::vector<std::thread> thread_pool;
	for (int i = 0; i < nthreads; i++)
	{
		thread_pool.emplace_back(
			[&]
			{
				for (int t = 0; t < times; t++)
				{
					counter.fetch_add(1, std::memory_order_relaxed);
				}
			});
	}
	for (auto &th : thread_pool)
	{
		th.join();
	}
}

// TODO 2：生产者放 1..n，消费者用条件变量取出求和
int produce_consume(int n)
{
	std::mutex m;
	std::condition_variable cv;
	std::queue<int> q;
	bool done = false;
	std::thread producer(
		[&]
		{
			for (int i = 1; i <= n; ++i)
			{
				{
					std::lock_guard<std::mutex> lock(m);
					q.push(i);
				}
				cv.notify_one();
			}

			{
				std::lock_guard<std::mutex> lock(m);
				done = true;
			}
			cv.notify_one();
		});

	int total = 0;
	for(;;)
	{
		std::unique_lock<std::mutex> lock(m);
		cv.wait(lock, [&]{return done || !q.empty();});
		if(!q.empty())
		{
			total = total + q.front();
			q.pop();
			continue;
		}
		else if(done)
		{
			break;
		}
	}
	producer.join();
	return total;
}

int main()
{
	std::atomic<int> counter{0};
	atomic_increment_many(counter, 1000, 4);
	CHECK_EQ(counter.load(), 4000);

	CHECK_EQ(produce_consume(10), 55);
	CHECK_EQ(produce_consume(1), 1);

	CHECK_REPORT();
}
