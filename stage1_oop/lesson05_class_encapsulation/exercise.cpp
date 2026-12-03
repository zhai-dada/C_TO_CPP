#include <cstddef>
#include <stdexcept>
#include <type_traits>

#include "lesson_check.h"

class Counter
{
public:
	explicit Counter(int start = 0);
	void increment();
	int value() const;

private:
	int value_;
};

class Buffer
{
public:
	explicit Buffer(std::size_t n);
	~Buffer();
	Buffer(const Buffer &) = delete;
	Buffer &operator=(const Buffer &) = delete;
	std::size_t size() const;
	int &at(std::size_t i);

private:
	int *data_;
	std::size_t size_;
};

// TODO 1：成员初始化列表设置 value_
Counter::Counter(int start) : value_(0)
{
	this->value_ = start;
}
// TODO 2：自增
void Counter::increment()
{
	this->value_++;
}
// TODO 3：只读访问
int Counter::value() const
{
	return this->value_;
}

// TODO 4：分配 n 个 int 并零初始化
Buffer::Buffer(std::size_t n) : data_(nullptr), size_(0)
{
	this->data_ = new int[n]{0};
	this->size_ = n;
}

// TODO 5：释放内存
Buffer::~Buffer()
{
	delete[] this->data_;
}
// TODO 6：返回长度
std::size_t Buffer::size() const
{
	return this->size_;
}
// TODO 7：带边界检查的元素访问
int &Buffer::at(std::size_t i)
{
	if(i >= this->size_)
	{
		throw std::out_of_range("i > size");
	}
	size_t a = 0;
	for(a = 0; a < i; a++);
	return data_[a];
}

int main()
{
	Counter c(5);
	c.increment();
	CHECK_EQ(c.value(), 6);

	Buffer buf(3);
	CHECK_EQ(buf.size(), 3u);
	buf.at(0) = 7;
	CHECK_EQ(buf.at(0), 7);
	CHECK_EQ(buf.at(2), 0);
	bool threw = false;
	try
	{
		(void)buf.at(3);
	}
	catch (const std::out_of_range &)
	{
		threw = true;
	}
	CHECK(threw);

	static_assert(!std::is_copy_constructible_v<Buffer>);
	CHECK_REPORT();
}
