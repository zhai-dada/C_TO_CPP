#include <cmath>
#include <ostream>
#include <sstream>
#include <string>

#include "lesson_check.h"

class Vec2 {
 public:
  Vec2(double x = 0.0, double y = 0.0);
  Vec2& operator+=(const Vec2& rhs);
  Vec2 operator+(const Vec2& rhs) const;
  double operator[](int i) const;
  bool operator==(const Vec2& rhs) const;
  explicit operator double() const;
  friend std::ostream& operator<<(std::ostream& os, const Vec2& v);

 private:
  double x_, y_;
};

Vec2::Vec2(double x, double y) : x_(x), y_(y) {}

Vec2& Vec2::operator+=(const Vec2& rhs) {
  x_ += rhs.x_;
  y_ += rhs.y_;
  return *this;
}

Vec2 Vec2::operator+(const Vec2& rhs) const {
  Vec2 result = *this;
  return result += rhs;
}

double Vec2::operator[](int i) const { return i == 0 ? x_ : y_; }

bool Vec2::operator==(const Vec2& rhs) const {
  return x_ == rhs.x_ && y_ == rhs.y_;
}

Vec2::operator double() const { return std::sqrt(x_ * x_ + y_ * y_); }

std::ostream& operator<<(std::ostream& os, const Vec2& v) {
  return os << '{' << v[0] << ", " << v[1] << '}';
}

int main() {
  Vec2 a{3, 4};
  Vec2 b{1, 2};
  Vec2 c = a + b;
  CHECK_NEAR(c[0], 4.0, 1e-9);
  CHECK_NEAR(c[1], 6.0, 1e-9);

  a += b;
  CHECK_NEAR(a[0], 4.0, 1e-9);
  const Vec2 expected{4, 6};
  CHECK(a == expected);

  std::ostringstream os;
  os << c;
  CHECK_EQ(os.str(), std::string("{4, 6}"));

  CHECK_NEAR(static_cast<double>(Vec2{3, 4}), 5.0, 1e-9);
  CHECK_REPORT();
}
