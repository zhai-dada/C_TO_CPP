#include <iostream>
#include <stdexcept>
#include <vector>

/**
 * 非 const 引用参数。
 * int& x 是“x 是某个 int 的别名”
 * 函数内部对 x 的任何修改直接作用于调用方传入的变量，调用时不需要取地址符
 * 相当于传递指针了
 */
void increment(int &x)
{
	++x;
}

/**
 * 传入一个verctor的引用，const 承诺里面不会对v进行修改
 */
int sum(const std::vector<int> &v)
{
	int total = 0;
	/**
	 * 这种for写法：for循环遍历v中的元素拷贝给x
	 * 只要对象支持 begin()/end()，就能用范围 for。std::vector、std::string、原生数组、std::map 都支持。
	 */
	for (const int x : v)
	{
		total += x;
	}
	return total;
}

const int& max_element(const std::vector<int>& v)
{
    if (v.empty())
    {
        throw std::invalid_argument("空容器");
    }
    const int* best = &v[0];

    for (const int& x : v)
    {
        if (x > *best)
        {
            best = &x;
        }
    }

    return *best;
}

/**
 * const 表示“只读”，但初始化可以发生在运行期。const int n = rand(); 合法。
 * constexpr 表示“编译期常量”，要求初始化必须在编译期完成。constexpr int n = rand(); 编译失败。
 */
constexpr int square(int x)
{
	return x * x;
}

/**
 * 机制				时机		失败后果	能否检查类型
 * #error			预处理		编译中止	不能，只能看宏
 * assert			运行期		程序 abort	能，但运行时才触发
 * static_assert	编译期		编译失败	能
 */
static_assert(square(5) == 25, "constexpr 必须能在编译期求值");

int main()
{
	int n = 41;
	increment(n);
	std::cout << "increment -> " << n << '\n';

	std::vector<int> v{1, 2, 3, 4};
	std::cout << "sum -> " << sum(v) << '\n';
	std::cout << "max -> " << max_element(v) << '\n';

	std::cout << "square(5) -> " << square(5) << '\n';

	return 0;
}
