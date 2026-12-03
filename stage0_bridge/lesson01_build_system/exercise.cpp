#include <string>

#include "lesson_check.h"

// TODO 1：用 C 链接实现整数加法（保留 extern "C"）
extern "C" int c_add(int a, int b) {
  (void)a;
  (void)b;
  return 0;
}

// TODO 2：实现两个重载，整数版本和浮点版本
int cpp_add(int a, int b) {
  (void)a;
  (void)b;
  return 0;
}
double cpp_add(double a, double b) {
  (void)a;
  (void)b;
  return 0.0;
}

// TODO 3：返回字符串 "C++17"
const char* compiler_name() {
  return "";
}

int main() {
  CHECK_EQ(c_add(2, 3), 5);
  CHECK_EQ(c_add(-2, 3), 1);
  CHECK_EQ(cpp_add(2, 3), 5);
  CHECK_NEAR(cpp_add(2.5, 3.5), 6.0, 1e-9);
  CHECK_EQ(std::string(compiler_name()), std::string("C++17"));

  CHECK_REPORT();
}
