#include <mutex>
#include <thread>
#include <vector>

#include "lesson_check.h"

// TODO 1：求 [begin,end) 整数和
int partial_sum(int begin, int end)
{
	int res = 0;
	for(int i = begin; i < end; i++)
	{
		res += i;
	}
	return res;
}

// TODO 2：开 nthreads 个线程并行求和，用 lock_guard 保护 total
int parallel_sum(int n, int nthreads)
{
	if(nthreads < 1)
	{
		nthreads = 1;
	}
	std::vector<std::thread> thread_pool;
	std::mutex lock_;
	int res = 0;
	for(int i = 0; i < nthreads; i++)
	{
		const int begin = i * n / nthreads;
		const int end = (i + 1) * n / nthreads;
		thread_pool.emplace_back(
			[&, begin, end]
			{
				const int pa = partial_sum(begin, end);
				std::lock_guard<std::mutex> lock(lock_);
				res += pa;
			}
		);
	}
	for(auto &th : thread_pool)
	{
		th.join();
	}
	return res;
}

// TODO 3：用 scoped_lock 同时锁 a、b，再把 v 加 1
void scoped_lock_two(std::mutex &a, std::mutex &b, int &v)
{
	std::scoped_lock(a, b);
	v++;
}

int main()
{
	CHECK_EQ(partial_sum(1, 5), 10);
	CHECK_EQ(parallel_sum(100, 4), 4950);
	CHECK_EQ(parallel_sum(10, 1), 45);

	std::mutex a, b;
	int v = 0;
	scoped_lock_two(a, b, v);
	CHECK_EQ(v, 1);

	CHECK_REPORT();
}
