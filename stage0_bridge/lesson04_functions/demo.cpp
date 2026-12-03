#include <iostream>

int area(int w, int h)
{
	return w * h;
}

double area(double r)
{
	return 3.14159265358979323846 * r * r;
}

int power(int base, int exp = 2)
{
	int result = 1;
	for (int i = 0; i < exp; ++i)
	{
		result *= base;
	}
	return result;
}

inline int twice(int x)
{
	return x * 2;
}

int apply(int x, int (*fn)(int))
{
	return fn(x);
}

int main()
{
	std::cout << "矩形 area(3,4) = " << area(3, 4) << '\n';
	std::cout << "圆 area(1.0)   = " << area(1.0) << '\n';
	std::cout << "power(3)       = " << power(3) << '\n';
	std::cout << "power(2,5)     = " << power(2, 5) << '\n';
	std::cout << "twice(21)      = " << twice(21) << '\n';
	// 函数指针只存代码地址，不存任何数据。非捕获 lambda 没有状态，它就是一个纯函数，代码地址足以完整描述它。
	// 捕获 lambda 有状态——捕获的变量被存成了 lambda 对象的成员变量。调用它时需要“代码地址 + 这份状态数据”两部分。
	// 函数指针只有地址，装不下状态，所以捕获 lambda 不能转函数指针，编译直接报错：
	std::cout << "apply(5,lambda)= " << apply(5, [](int v){ return v * v; }) << '\n';
	return 0;
}
