#include <cstddef>
#include <string>
#include <vector>

#include "lesson_check.h"

template <typename T>
T max_value(T a, T b);

template <typename T>
class Stack
{
public:
	void push(const T &v);
	T pop();
	std::size_t size() const;

private:
	std::vector<T> data_;
};

template <typename T>
const char *type_name();
template <>
const char *type_name<int>();
template <>
const char *type_name<double>();

// TODO 1：返回较大值
template <typename T>
T max_value(T a, T b)
{
	return ((a) > (b) ? (a) : (b));
}

// TODO 2：入栈
template <typename T>
void Stack<T>::push(const T &v)
{
	this->data_.push_back(v);
}
// TODO 3：弹出栈顶
template <typename T>
T Stack<T>::pop()
{
	T res = this->data_.back();
	this->data_.pop_back();
	return res;
}
// TODO 4：元素个数
template <typename T>
std::size_t Stack<T>::size() const
{
	return this->data_.size();
}

// TODO 5/6：特化
template <typename T>
const char *type_name()
{
	return "Uknown";
}
template <>
const char *type_name<int>()
{
	return "int";
}
template <>
const char *type_name<double>()
{
	return "double";
}

int main()
{
	CHECK_EQ(max_value(3, 5), 5);
	CHECK_NEAR(max_value(2.5, 1.5), 2.5, 1e-9);

	Stack<int> s;
	s.push(1);
	s.push(2);
	CHECK_EQ(s.size(), 2u);
	CHECK_EQ(s.pop(), 2);
	CHECK_EQ(s.size(), 1u);

	CHECK_EQ(std::string(type_name<int>()), std::string("int"));
	CHECK_EQ(std::string(type_name<double>()), std::string("double"));

	CHECK_REPORT();
}
