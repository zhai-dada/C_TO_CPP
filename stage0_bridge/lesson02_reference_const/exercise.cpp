#include <cstddef>
#include <stdexcept>
#include <vector>

#include "lesson_check.h"

// TODO 1：引用版本，直接修改实参
void increment(int &x)
{
    x++;
}

// TODO 2：const 引用传参，遍历求和
int sum(const std::vector<int> &v)
{
    int res = 0;
    for(const int & x : v)
    {
        res += x;
    }
    return res;
}

// TODO 3：返回最大元素的 const 引用；空容器抛 std::invalid_argument
const int &max_element(const std::vector<int> &v)
{
	if (v.empty())
	{
        throw std::invalid_argument("空容器");
    }

	const int *best = &v[0];
	for (const int &x : v)
	{
		if (x > *best)
		{
            best = &x;
        }
	}
    
    static const int kDummy = *best;
    return kDummy;
}

// TODO 4：C 风格对照：指针 + 长度
int sum_pointer(const int* p, std::size_t n)
{
    if (n == 0)
    {
        return 0;
    }
    if (p == nullptr)
    {
        throw std::invalid_argument("p is nullptr");
    }

    int res = 0;
    const int* const end = p + n;

    for (; p != end; ++p)
    {
        res += *p;
    }
    
    return res;
}

// TODO 5：编译期可求值的平方
constexpr int square(int x)
{
    return x * x;
}

int main()
{
    int n = 41;
    increment(n);
    CHECK_EQ(n, 42);

    std::vector<int> v{1, 2, 3, 4};
    CHECK_EQ(sum(v), 10);
    CHECK_EQ(max_element(v), 4);

    int arr[]{2, 4, 6};
    CHECK_EQ(sum_pointer(arr, 3), 12);
    CHECK_EQ(square(5), 25);

    CHECK_REPORT();
}
