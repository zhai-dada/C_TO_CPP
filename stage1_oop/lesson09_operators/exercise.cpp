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

// TODO 1：this 加 rhs，返回 *this
Vec2& Vec2::operator+=(const Vec2& rhs) {
  (void)rhs;
  return *this;
}
// TODO 2：复用 += 实现 +
Vec2 Vec2::operator+(const Vec2& rhs) const {
  (void)rhs;
  return Vec2{};
}
// TODO 3：i==0 返回 x，否则返回 y
double Vec2::operator[](int i) const {
  (void)i;
  return 0.0;
}
// TODO 4：两个分量都相等
bool Vec2::operator==(const Vec2& rhs) const {
  (void)rhs;
  return false;
}
// TODO 5：返回向量长度 sqrt(x²+y²)
Vec2::operator double() const { return 0.0; }

// TODO 6：输出 {x, y}
std::ostream& operator<<(std::ostream& os, const Vec2& v) {
  (void)v;
  return os;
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
