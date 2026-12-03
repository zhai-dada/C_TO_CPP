#include <atomic>
#include <future>
#include <mutex>
#include <shared_mutex>
#include <future>
#include <vector>

#include "lesson_check.h"

// TODO 1：用 async + get 返回 a+b
int async_add(int a, int b)
{
	auto f = std::async(std::launch::deferred, 
		[](int x, int y)
		{
			return x + y;
		}, a, b);
	return f.get();
}

// TODO 2：多个 future 并行求和
int parallel_sum_async(int n, int chunks)
{
	if (chunks < 1)
	{
		chunks = 1;
	}

	std::vector<std::future<int>> futures;

	for (int c = 0; c < chunks; ++c)
	{
		const int begin = n * c / chunks;
		const int end = n * (c + 1) / chunks;
		futures.push_back(std::async(std::launch::async,
			[begin, end]
			{
				int total = 0;
				for (int i = begin; i < end; ++i) total += i;
				return total;
			}));
	}
	int total = 0;
	for (auto &f : futures)
	{
		total += f.get();
	}
	return total;
}

// TODO 3：两次 relaxed fetch_add，最后 acquire load
int relaxed_counter()
{
	std::atomic<int> c{0};
	c.fetch_add(1, std::memory_order_relaxed);
	c.fetch_add(2, std::memory_order_relaxed);
	return c.load(std::memory_order_acquire);
}

// TODO 4：共享读
int shared_read_value(std::shared_mutex &m, int &value)
{
	std::shared_lock lock(m);
	return value;
}

// TODO 5：独占写
void exclusive_write(std::shared_mutex &m, int &value, int v)
{
	std::unique_lock lock(m);
	value = v;
}

int main()
{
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
