#include <type_traits>
#include <utility>
#include <vector>

#include "lesson_check.h"

inline constexpr int kMagic = 42;

struct NoMove
{
	explicit NoMove(int v) : value(v) {}
	NoMove(const NoMove &) = delete;
	NoMove(NoMove &&) = delete;
	int value;
};

std::pair<int, int> min_max(const std::vector<int> &v);
NoMove make_no_move(int v);
[[nodiscard]] int twice(int x);

// TODO 1：返回 {最小值, 最大值}；空容器返回 {0,0}
std::pair<int, int> min_max(const std::vector<int> &v)
{
	if(v.empty())
	{
		return {0, 0};
	}
	int lo = v[0], hi = v[0];
	for(auto x : v)
	{
		if(x > hi)
		{
			hi = x;
		}
		else if(x < lo)
		{
			lo = x;
		}
	}
	return {lo, hi};
}

// TODO 2：利用保证复制 elimin，直接返回 NoMove(v)
NoMove make_no_move(int v)
{
	return NoMove(v);
}

// TODO 3：返回 2*x
[[nodiscard]] int twice(int x)
{
	return (2 * x);
}

int main()
{
	std::vector<int> v{3, 1, 4, 1, 5};
	auto [lo, hi] = min_max(v);
	CHECK_EQ(lo, 1);
	CHECK_EQ(hi, 5);

	auto obj = make_no_move(9);
	CHECK_EQ(obj.value, 9);
	CHECK_EQ(twice(21), 42);
	CHECK_EQ(kMagic, 42);

	static_assert(!std::is_copy_constructible_v<NoMove>);
	static_assert(!std::is_move_constructible_v<NoMove>);
	CHECK_REPORT();
}
