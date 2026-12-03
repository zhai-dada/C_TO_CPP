#include <cstddef>
#include <string>
#include <vector>

#include "lesson_check.h"

template <typename T>
T max_value(T a, T b);

template <typename T>
class Stack {
 public:
  void push(const T& v);
  T pop();
  std::size_t size() const;

 private:
  std::vector<T> data_;
};

template <typename T>
const char* type_name();
template <>
const char* type_name<int>();
template <>
const char* type_name<double>();

// TODO 1：返回较大值
template <typename T>
T max_value(T a, T b) {
  (void)b;
  return a;
}

// TODO 2：入栈
template <typename T>
void Stack<T>::push(const T& v) {
  (void)v;
}
// TODO 3：弹出栈顶
template <typename T>
T Stack<T>::pop() {
  return T{};
}
// TODO 4：元素个数
template <typename T>
std::size_t Stack<T>::size() const {
  return 0;
}

// TODO 5/6：特化
template <>
const char* type_name<int>() {
  return "?";
}
template <>
const char* type_name<double>() {
  return "?";
}

int main() {
  CHECK_EQ(max_value(3, 5), 5);
  CHECK_NEAR(max_value(2.5, 1.5), 2.5, 1e-9);

  Stack<int> s;
  s.push(1);
  s.push(2);
  CHECK_EQ(s.size(), 2u);
  CHECK_EQ(s.pop(), 2);
  CHECK_EQ(s.size(), 1u);

  CHECK_EQ(std::string(type_name<int>()), std::string("int"));
  CHECK_EQ(std::string(type_name<double>()), std::string("double"));

  CHECK_REPORT();
}
