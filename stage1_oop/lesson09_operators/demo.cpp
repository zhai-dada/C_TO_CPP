#include <cmath>
#include <iostream>
#include <sstream>

class Vec2
{
public:
	Vec2(double x = 0.0, double y = 0.0) : x_(x), y_(y) {}

	Vec2 &operator+=(const Vec2 &rhs)
	{
		x_ += rhs.x_;
		y_ += rhs.y_;
		return *this;
	}
	Vec2 operator+(const Vec2 &rhs) const
	{
		Vec2 result = *this;
		return result += rhs;
	}
	double operator[](int i) const
	{
		return i == 0 ? x_ : y_;
	}
	bool operator==(const Vec2 &rhs) const
	{
		return x_ == rhs.x_ && y_ == rhs.y_;
	}

	explicit operator double() const
	{
		return std::sqrt(x_ * x_ + y_ * y_);
	}

	friend std::ostream &operator<<(std::ostream &os, const Vec2 &v)
	{
		return os << '{' << v[0] << ", " << v[1] << '}';
	}

private:
	double x_, y_;
};

int main()
{
	Vec2 a{3, 4}, b{1, 2};
	Vec2 c = a + b;
	Vec2 d = c;
	std::cout << "a + b = " << c << '\n';
	std::cout << "d = c" << d << '\n';
	std::cout << "len(a) = " << static_cast<double>(a) << '\n';
	return 0;
}
