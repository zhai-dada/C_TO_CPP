#include <iostream>

// extern "C"：符号名不做 C++ mangling，可以和 C 编译的目标文件互操作
extern "C" int c_add(int a, int b) {
  return a + b;
}

// C++ 链接：同名函数可重载，C 中这是重复定义错误
int cpp_add(int a, int b) {
  return a + b;
}
double cpp_add(double a, double b) {
  return a + b;
}

int main() {
  std::cout << "C 链接 c_add(2, 3) = " << c_add(2, 3) << '\n';
  std::cout << "C++ 重载 cpp_add(2, 3)   = " << cpp_add(2, 3) << '\n';
  std::cout << "C++ 重载 cpp_add(2.5,3.5) = " << cpp_add(2.5, 3.5) << '\n';

#ifdef __cplusplus
  std::cout << "__cplusplus 已定义，当前是 C++ 编译单元\n";
#else
  std::cout << "当前是 C 编译单元\n";
#endif

  return 0;
}
