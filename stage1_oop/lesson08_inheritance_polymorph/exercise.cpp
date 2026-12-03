#include <memory>
#include <string>
#include <vector>

#include "lesson_check.h"

constexpr double kPi = 3.14159265358979323846;

class Shape
{
public:
	virtual ~Shape() = default;
	virtual double area() const = 0;
	virtual const char *name() const
	{
		return "Shape";
	}
};

class Circle : public Shape
{
public:
	explicit Circle(double r);
	double area() const override;
	const char *name() const override;

private:
	double r_;
};

class Rect : public Shape
{
public:
	Rect(double w, double h);
	double area() const override;
	const char *name() const override;

private:
	double w_, h_;
};

double total_area(const std::vector<std::unique_ptr<Shape>> &shapes);

// TODO 1：保存半径
Circle::Circle(double r) : r_(0.0)
{
	this->r_ = r;
}

// TODO 2：πr²
double Circle::area() const
{
	return kPi * this->r_ * this->r_;
}

// TODO 3：返回 "Circle"
const char *Circle::name() const
{
	return "Circle";
}

// TODO 4：保存宽高
Rect::Rect(double w, double h) : w_(0.0), h_(0.0)
{
	this->w_ = w;
	this->h_ = h;
}

// TODO 5：w*h
double Rect::area() const
{
	return this->h_ * this->w_;
}

// TODO 6：返回 "Rect"
const char *Rect::name() const
{
	return "Rect";
}

// TODO 7：遍历求和
double total_area(const std::vector<std::unique_ptr<Shape>> &shapes)
{
	double res = 0.0;
	for(const auto &shape : shapes)
	{
		res = res + shape->area();
	}
	return res;
}

int main()
{
	Circle c(1.0);
	CHECK_NEAR(c.area(), kPi, 1e-9);
	CHECK_EQ(std::string(c.name()), std::string("Circle"));

	Rect r(3.0, 4.0);
	CHECK_EQ(r.area(), 12.0);
	CHECK_EQ(std::string(r.name()), std::string("Rect"));

	std::vector<std::unique_ptr<Shape>> shapes;
	shapes.push_back(std::make_unique<Circle>(1.0));
	shapes.push_back(std::make_unique<Rect>(3.0, 4.0));

	Shape *base = &c;
	CHECK_NEAR(base->area(), kPi, 1e-9); // 多态分派
	CHECK(dynamic_cast<Circle *>(base) != nullptr);
	CHECK_NEAR(total_area(shapes), kPi + 12.0, 1e-9);

	CHECK_REPORT();
}
