#include <array>
#include <cstddef>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "lesson_check.h"

// TODO 1：返回 {2,4,...,2n}
std::vector<int> make_evens(int n)
{
	std::vector<int> res;
	res.reserve(static_cast<std::size_t>(n));
	for(int i = 1; i <= n; i++)
	{
		res.push_back(i * 2);
	}
	return res;
}

// TODO 2：value 求和
int sum_map(const std::map<std::string, int> &m)
{
	int res = 0;
	for(auto kv : m)
	{
		res += kv.second;
	}
	return res;
}

// TODO 3：键存在返回 1，否则 0
std::size_t count_key(const std::unordered_map<std::string, int> &m, const std::string &key)
{
	return m.count(key);
}

// TODO 4：三个元素都填 v
std::array<int, 3> fill_array(int v)
{
	std::array<int, 3> res;
	for(int i = 0; i < 3; i++)
	{
		res[i] = v;
	} 
	return res;
}

// TODO 5：拼接所有字符串
std::string concat(const std::vector<std::string> &parts)
{
	std::string res;
	for(auto i : parts)
	{
		res += i;
	}
	return res;
}

int main()
{
	auto evens = make_evens(4);
	CHECK_EQ(evens.size(), 4u);
	CHECK_EQ(evens[0], 2);
	CHECK_EQ(evens[3], 8);

	std::map<std::string, int> m{{"a", 1}, {"b", 2}};
	CHECK_EQ(sum_map(m), 3);

	std::unordered_map<std::string, int> um{{"x", 5}};
	CHECK_EQ(count_key(um, "x"), 1u);
	CHECK_EQ(count_key(um, "y"), 0u);

	auto arr = fill_array(7);
	CHECK_EQ(arr.size(), 3u);
	CHECK_EQ(arr[1], 7);

	std::vector<std::string> parts{"a", "b", "c"};
	CHECK_EQ(concat(parts), std::string("abc"));

	CHECK_REPORT();
}
