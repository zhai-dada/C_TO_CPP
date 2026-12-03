#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <type_traits>

class Counter {
 public:
  explicit Counter(int start = 0) : value_(start) {}
  void increment() { ++value_; }
  int value() const { return value_; }

 private:
  int value_;
};

class Buffer {
 public:
  explicit Buffer(std::size_t n) : data_(new int[n]{}), size_(n) {}
  ~Buffer() { delete[] data_; }

  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;

  std::size_t size() const { return size_; }
  int& at(std::size_t i) {
    if (i >= size_) throw std::out_of_range("Buffer::at");
    return data_[i];
  }

 private:
  int* data_;
  std::size_t size_;
};

int main() {
  Counter c(5);
  c.increment();
  std::cout << "Counter = " << c.value() << '\n';

  Buffer buf(3);
  buf.at(0) = 7;
  buf.at(2) = 9;
  std::cout << "Buffer size=" << buf.size() << " buf[0]=" << buf.at(0) << '\n';

  static_assert(!std::is_copy_constructible_v<Buffer>);
  return 0;
}
