#include <memory>
#include <string>
#include <vector>

#include "lesson_check.h"

constexpr double kPi = 3.14159265358979323846;

class Shape {
 public:
  virtual ~Shape() = default;
  virtual double area() const = 0;
  virtual const char* name() const { return "Shape"; }
};

class Circle : public Shape {
 public:
  explicit Circle(double r);
  double area() const override;
  const char* name() const override;

 private:
  double r_;
};

class Rect : public Shape {
 public:
  Rect(double w, double h);
  double area() const override;
  const char* name() const override;

 private:
  double w_, h_;
};

double total_area(const std::vector<std::unique_ptr<Shape>>& shapes);

Circle::Circle(double r) : r_(r) {}
double Circle::area() const { return kPi * r_ * r_; }
const char* Circle::name() const { return "Circle"; }

Rect::Rect(double w, double h) : w_(w), h_(h) {}
double Rect::area() const { return w_ * h_; }
const char* Rect::name() const { return "Rect"; }

double total_area(const std::vector<std::unique_ptr<Shape>>& shapes) {
  double total = 0.0;
  for (const auto& s : shapes) total += s->area();
  return total;
}

int main() {
  Circle c(1.0);
  CHECK_NEAR(c.area(), kPi, 1e-9);
  CHECK_EQ(std::string(c.name()), std::string("Circle"));

  Rect r(3.0, 4.0);
  CHECK_EQ(r.area(), 12.0);
  CHECK_EQ(std::string(r.name()), std::string("Rect"));

  std::vector<std::unique_ptr<Shape>> shapes;
  shapes.push_back(std::make_unique<Circle>(1.0));
  shapes.push_back(std::make_unique<Rect>(3.0, 4.0));

  Shape* base = &c;
  CHECK_NEAR(base->area(), kPi, 1e-9);
  CHECK(dynamic_cast<Circle*>(base) != nullptr);
  CHECK_NEAR(total_area(shapes), kPi + 12.0, 1e-9);

  CHECK_REPORT();
}
