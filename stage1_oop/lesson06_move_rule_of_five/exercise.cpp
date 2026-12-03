#include <algorithm>
#include <cstddef>
#include <type_traits>
#include <utility>

#include "lesson_check.h"

class DynArray
{
public:
	explicit DynArray(std::size_t n);
	~DynArray();
	DynArray(const DynArray &other);
	DynArray &operator=(const DynArray &other);
	DynArray(DynArray &&other) noexcept;
	DynArray &operator=(DynArray &&other) noexcept;
	std::size_t size() const;
	int &operator[](std::size_t i);
	const int &operator[](std::size_t i) const;

private:
	int *data_;
	std::size_t size_;
};

DynArray::DynArray(std::size_t n) : data_(new int[n]{}), size_(n) {}
DynArray::~DynArray() { delete[] data_; }

std::size_t DynArray::size() const { return size_; }

int &DynArray::operator[](std::size_t i) { return data_[i]; }

const int &DynArray::operator[](std::size_t i) const { return data_[i]; }

// TODO 1：深拷贝构造
DynArray::DynArray(const DynArray &other) : data_(new int[other.size_]), size_(other.size_)
{
	std::copy(other.data_, other.data_ + other.size_, data_);
}

// TODO 2：深拷贝赋值（先分配新内存，成功后才释放旧内存）
DynArray &DynArray::operator=(const DynArray &other)
{
	if(this != &other)
	{
		int *fresh = new int[other.size_];
		std::copy(other.data_, other.data_ + other.size_, fresh);
		delete[] data_;
		data_ = fresh;
		size_ = other.size_;
	}
	return *this;
}
// TODO 3：移动构造，接管 other 的资源并置空 other
DynArray::DynArray(DynArray &&other) noexcept : data_(other.data_), size_(other.size_)
{
	other.data_ = nullptr;
	other.size_ = 0;
}
// TODO 4：移动赋值，先释放自己再接管
DynArray &DynArray::operator=(DynArray &&other) noexcept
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

int main()
{
	DynArray a(3);
	a[0] = 1;
	a[1] = 2;
	a[2] = 3;
	CHECK_EQ(a.size(), 3u);
	CHECK_EQ(a[1], 2);

	DynArray b = a;
	CHECK_EQ(b[0], 1);
	b[0] = 9;
	CHECK_EQ(a[0], 1); // 深拷贝应互不影响

	DynArray c = std::move(b);
	CHECK_EQ(c[0], 9);
	CHECK_EQ(b.size(), 0u); // 源对象应被置空

	DynArray d(1);
	d = std::move(c);
	CHECK_EQ(d[0], 9);
	CHECK_EQ(c.size(), 0u);

	const DynArray &cd = d;
	CHECK_EQ(cd[0], 9);

	static_assert(std::is_nothrow_move_constructible_v<DynArray>);
	CHECK_REPORT();
}
