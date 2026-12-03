#include <iostream>
#include <utility>
#include <vector>

inline constexpr int kMagic = 42;

struct NoMove
{
	explicit NoMove(int v) : value(v) {}
	NoMove(const NoMove &) = delete;
	NoMove(NoMove &&) = delete;
	int value;
};

NoMove make_no_move(int v)
{
	return NoMove(v);
}

[[nodiscard]] int twice(int x)
{
	return x * 2;
}

std::pair<int, int> min_max(const std::vector<int> &v)
{
	if (v.empty())
	{
		return {0, 0};
	}
	int lo = v[0], hi = v[0];
	for (int x : v)
	{
		if (x < lo)
		{
			lo = x;
		}
		if (x > hi)
		{
			hi = x;
		}
	}
	return {lo, hi};
}

int main()
{
	std::vector<int> v{3, 1, 4, 1, 5};
	auto [lo, hi] = min_max(v);
	std::cout << "min=" << lo << " max=" << hi << '\n';

	auto obj = make_no_move(9);
	std::cout << "NoMove.value=" << obj.value << '\n';
	std::cout << "twice=" << twice(21) << " kMagic=" << kMagic << '\n';
	return 0;
}
