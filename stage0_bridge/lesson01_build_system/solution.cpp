#include <string>

#include "lesson_check.h"

extern "C" int c_add(int a, int b) {
  return a + b;
}

int cpp_add(int a, int b) {
  return a + b;
}
double cpp_add(double a, double b) {
  return a + b;
}

const char* compiler_name() {
  return "C++17";
}

int main() {
  CHECK_EQ(c_add(2, 3), 5);
  CHECK_EQ(c_add(-2, 3), 1);
  CHECK_EQ(cpp_add(2, 3), 5);
  CHECK_NEAR(cpp_add(2.5, 3.5), 6.0, 1e-9);
  CHECK_EQ(std::string(compiler_name()), std::string("C++17"));

  CHECK_REPORT();
}
