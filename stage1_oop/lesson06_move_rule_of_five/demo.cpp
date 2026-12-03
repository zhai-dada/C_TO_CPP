#include <algorithm>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>

class DynArray
{
public:
	explicit DynArray(std::size_t n) : data_(new int[n]{}), size_(n) {}

	/**
	 * 析构函数
	 * 释放 new[] 的内存
	 */
	~DynArray() { delete[] data_; }

	/**
	 * 拷贝构造
	 * DynArray(const DynArray&)
	 * 深拷贝，两个对象各自独立
	 * 成员变量直接被拷贝出来一份
	 */
	DynArray(const DynArray &other) : data_(new int[other.size_]), size_(other.size_)
	{
		std::copy(other.data_, other.data_ + other.size_, data_);
	}

	/**
	 * 拷贝赋值
	 * operator=(const DynArray&)
	 * 深拷贝，处理自赋值和异常安全
	 */
	DynArray &operator=(const DynArray &other)
	{
		if (this != &other)
		{
			int *fresh = new int[other.size_];
			std::copy(other.data_, other.data_ + other.size_, fresh);
			delete[] data_;
			data_ = fresh;
			size_ = other.size_;
		}
		return *this;
	}

	/**
	 * 移动构造
	 * DynArray(DynArray&&) noexcept
	 * 偷指针，源对象置空
	 * 
	 * noexcept 承诺不会抛出异常
	 */
	DynArray(DynArray &&other) noexcept : data_(other.data_), size_(other.size_)
	{
		other.data_ = nullptr;
		other.size_ = 0;
	}

	/**
	 * 移动赋值
	 * operator=(DynArray&&) noexcept
	 * 释放自己、偷指针、源对象置空
	 */
	DynArray &operator=(DynArray &&other) noexcept
	{
		if (this != &other)
		{
			delete[] data_;
			data_ = other.data_;
			size_ = other.size_;
			other.data_ = nullptr;
			other.size_ = 0;
		}
		return *this;
	}

	std::size_t size() const
	{
		return size_;
	}

	int &operator[](std::size_t i)
	{
		return data_[i];
	}

	const int &operator[](std::size_t i) const
	{
		return data_[i];
	}

private:
	int *data_;
	std::size_t size_;
};

int main()
{
	DynArray a(3);
	a[0] = 1;
	a[1] = 2;
	a[2] = 3;

	DynArray b = a; // 深拷贝
	b[0] = 9;
	std::cout << "a[0]=" << a[0] << " b[0]=" << b[0] << '\n';

	DynArray c = std::move(b); // 偷资源
	std::cout << "c[0]=" << c[0] << " b.size=" << b.size() << '\n';

	static_assert(std::is_nothrow_move_constructible_v<DynArray>);
	return 0;
}
