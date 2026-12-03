#include <cstddef>
#include <stdexcept>
#include <type_traits>

#include "lesson_check.h"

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
  CHECK_EQ(c.value(), 6);

  Buffer buf(3);
  CHECK_EQ(buf.size(), 3u);
  buf.at(0) = 7;
  CHECK_EQ(buf.at(0), 7);
  CHECK_EQ(buf.at(2), 0);
  bool threw = false;
  try {
    (void)buf.at(3);
  } catch (const std::out_of_range&) {
    threw = true;
  }
  CHECK(threw);

  static_assert(!std::is_copy_constructible_v<Buffer>);
  CHECK_REPORT();
}
