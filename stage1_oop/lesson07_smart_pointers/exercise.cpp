#include <cstddef>
#include <memory>

#include "lesson_check.h"

// TODO 1：用 std::make_unique
std::unique_ptr<int> make_int(int v)
{
	return std::make_unique<int>(v);
}

// TODO 2：用 std::make_shared
std::shared_ptr<int> make_shared_int(int v)
{
	return std::make_shared<int>(v);
}

// TODO 3：lock() 成功返回 *ptr，失败返回 -1
int read_weak(const std::weak_ptr<int> &w)
{
	if(auto locked = w.lock())
	{
		return *locked;
	}
	return -1;
}

// TODO 4：分配 n 个 int 并全部填 value
std::unique_ptr<int[]> make_array(std::size_t n, int value)
{
	auto a = std::make_unique<int[]>(n);
	for(std::size_t i = 0; i < n; i++)
	{
		a[i] = value;
	}
	return a;
}

// TODO 5：求和
int sum_array(const std::unique_ptr<int[]> &a, std::size_t n)
{
	int res = 0;
	for(std::size_t i = 0; i < n; i++)
	{
		res = res + a[i];
	}
	return res;
}

int main()
{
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
