#include <cstddef>
#include <iostream>
#include <memory>

std::unique_ptr<int> make_int(int v)
{
	// 资源独占，只能move不能拷贝
	return std::make_unique<int>(v);
}

std::shared_ptr<int> make_shared_int(int v)
{
	// 计数清零才会释放
	return std::make_shared<int>(v);
}

int read_weak(const std::weak_ptr<int> &w)
{
	// weak_ptr 搭配 shared_ptr使用
	if (auto locked = w.lock())
	{
		return *locked;
	}

	return -1;
}

std::unique_ptr<int[]> make_array(std::size_t n, int value)
{
	auto a = std::make_unique<int[]>(n);

	for (std::size_t i = 0; i < n; ++i)
	{
		a[i] = value;
	}

	return a;
}

int main()
{
	auto p = make_int(42);
	std::cout << "unique_ptr = " << *p << '\n';

	auto s = make_shared_int(7);
	std::weak_ptr<int> w = s;
	std::cout << "weak alive = " << read_weak(w) << ", use_count=" << s.use_count() << '\n';
	s.reset();
	std::cout << "weak dead = " << read_weak(w) << '\n';

	auto a = make_array(3, 5);
	std::cout << "array[0]=" << a[0] << " array[2]=" << a[2] << '\n';
	return 0;
}
