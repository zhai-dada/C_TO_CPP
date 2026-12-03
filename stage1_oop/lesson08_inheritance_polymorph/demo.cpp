#include <iostream>
#include <memory>
#include <vector>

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
	explicit Circle(double r) : r_(r) {}
	double area() const override
	{
		return kPi * r_ * r_;
	}
	const char *name() const override
	{
		return "Circle";
	}

private:
	double r_;
};

class Rect : public Shape
{
public:
	Rect(double w, double h) : w_(w), h_(h) {}
	double area() const override
	{
		return w_ * h_;
	}
	const char *name() const override
	{
		return "Rect";
	}

private:
	double w_, h_;
};

class Square final : public Rect
{
public:
	explicit Square(double side) : Rect(side, side) {}
	const char *name() const override
	{
		return "Square";
	}
};

double total_area(const std::vector<std::unique_ptr<Shape>> &shapes)
{
	double total = 0.0;
	for (const auto &s : shapes)
	{
		total += s->area();
	}
	return total;
}

int main()
{
	std::vector<std::unique_ptr<Shape>> shapes;
	shapes.push_back(std::make_unique<Circle>(1.0));
	shapes.push_back(std::make_unique<Rect>(3.0, 4.0));
	shapes.push_back(std::make_unique<Square>(2.0));

	for (const auto &s : shapes)
	{
		std::cout << s->name() << " area=" << s->area() << '\n';
	}
	std::cout << "total=" << total_area(shapes) << '\n';
	return 0;
}
