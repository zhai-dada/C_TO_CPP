#include <iostream>

int area(int w, int h) { return w * h; }
double area(double r) { return 3.14159265358979323846 * r * r; }

int power(int base, int exp = 2) {
  int result = 1;
  for (int i = 0; i < exp; ++i) result *= base;
  return result;
}

inline int twice(int x) { return x * 2; }

int apply(int x, int (*fn)(int)) { return fn(x); }

int main() {
  std::cout << "矩形 area(3,4) = " << area(3, 4) << '\n';
  std::cout << "圆 area(1.0)   = " << area(1.0) << '\n';
  std::cout << "power(3)       = " << power(3) << '\n';
  std::cout << "power(2,5)     = " << power(2, 5) << '\n';
  std::cout << "twice(21)      = " << twice(21) << '\n';
  std::cout << "apply(5,lambda)= " << apply(5, [](int v) { return v * v; }) << '\n';
  return 0;
}
