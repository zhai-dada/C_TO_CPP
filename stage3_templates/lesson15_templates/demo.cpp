#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

template <typename T>
T max_value(T a, T b) {
  return a > b ? a : b;
}

template <typename T>
class Stack {
 public:
  void push(const T& v) { data_.push_back(v); }
  T pop() {
    T v = data_.back();
    data_.pop_back();
    return v;
  }
  std::size_t size() const { return data_.size(); }

 private:
  std::vector<T> data_;
};

template <typename T>
const char* type_name() {
  return "unknown";
}
template <>
const char* type_name<int>() {
  return "int";
}
template <>
const char* type_name<double>() {
  return "double";
}

int main() {
  std::cout << "max(3,5) = " << max_value(3, 5) << '\n';
  std::cout << "max(2.5,1.5) = " << max_value(2.5, 1.5) << '\n';

  Stack<int> s;
  s.push(1);
  s.push(2);
  std::cout << "pop = " << s.pop() << ", size = " << s.size() << '\n';
  std::cout << "type = " << type_name<int>() << ", " << type_name<double>() << '\n';
  return 0;
}
