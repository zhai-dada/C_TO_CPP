#include <cstddef>
#include <iostream>
#include <type_traits>
#include <vector>

std::vector<int> make_range(int n)
{
	std::vector<int> v{};

    if (n <= 0)
    {
		return v;
	}
	v.reserve(static_cast<std::size_t>(n));
	for (int i = 0; i < n; ++i)
	{
		v.push_back(i);
	}
	return v;
}

double half(int x)
{
	auto value = x / 2.0;
	return value;
}

int pick(int *)
{
	return 1;
}

int pick(int)
{
	return 2;
}

/**
 * C++ 标准里 NULL 的定义是“整数常量表达式，值为 0”。GCC 把它实现为 __null（一种特殊的整数常量），但本质仍是整数。
 * 会被重载
 */
int pick(long x)
{
	return x;
}

std::size_t element_type_size(const std::vector<int> &v)
{
	// 编译器把 表达式 的类型推导出来，作为变量名声明的类型。表达式不会被求值，只做类型分析
	/**
	 * int x = 0;
		decltype(x)    a = x;   // a 是 int      —— 单独一个变量名，得到变量的声明类型
		decltype((x))  b = x;   // b 是 int&     —— 加了括号变成表达式，得到引用
	 */
	decltype(v.size()) n = v.size();
	return sizeof(n);
}

int main()
{
	auto r = make_range(4);
	std::cout << "range:";
	for (int x : r)
	{
		std::cout << ' ' << x;
	}

	std::cout << '\n';

	std::cout << "half(7) = " << half(7) << '\n';
	std::cout << "pick(nullptr) = " << pick(nullptr) << '\n';
	std::cout << "pick(NULL) = " << pick(NULL) << '\n';
	std::cout << "pick(5) = " << pick(5) << '\n';
	std::cout << "sizeof(decltype(v.size())) = " << element_type_size(r) << '\n';
	
	static_assert(std::is_same_v<decltype(half(1)), double>);
	return 0;
}
