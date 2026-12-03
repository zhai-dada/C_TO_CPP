#include "lesson_check.h"

int area(int w, int h);
double area(double r);
int power(int base, int exp = 2);
inline int twice(int x);
int apply(int x, int (*fn)(int));

// TODO 1：矩形面积
int area(int w, int h) {
  (void)w;
  (void)h;
  return 0;
}

// TODO 2：圆面积，π = 3.14159265358979323846
double area(double r) {
  (void)r;
  return 0.0;
}

// TODO 3：base 的 exp 次方（声明处已有默认参数 2）
int power(int base, int exp) {
  (void)base;
  (void)exp;
  return 0;
}

// TODO 4：返回两倍
inline int twice(int x) {
  (void)x;
  return 0;
}

// TODO 5：调用传入的函数指针
int apply(int x, int (*fn)(int)) {
  (void)x;
  (void)fn;
  return 0;
}

int main() {
  CHECK_EQ(area(3, 4), 12);
  CHECK_NEAR(area(1.0), 3.14159265358979323846, 1e-9);
  CHECK_EQ(power(3), 9);
  CHECK_EQ(power(2, 5), 32);
  CHECK_EQ(twice(21), 42);
  CHECK_EQ(apply(5, [](int v) { return v * v; }), 25);

  CHECK_REPORT();
}
