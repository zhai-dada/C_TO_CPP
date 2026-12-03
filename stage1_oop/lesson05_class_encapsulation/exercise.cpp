#include <cstddef>
#include <stdexcept>
#include <type_traits>

#include "lesson_check.h"

class Counter {
 public:
  explicit Counter(int start = 0);
  void increment();
  int value() const;

 private:
  int value_;
};

class Buffer {
 public:
  explicit Buffer(std::size_t n);
  ~Buffer();
  Buffer(const Buffer&) = delete;
  Buffer& operator=(const Buffer&) = delete;
  std::size_t size() const;
  int& at(std::size_t i);

 private:
  int* data_;
  std::size_t size_;
};

// TODO 1：成员初始化列表设置 value_
Counter::Counter(int start) : value_(0) {
  (void)start;
}
// TODO 2：自增
void Counter::increment() {}
// TODO 3：只读访问
int Counter::value() const { return 0; }

// TODO 4：分配 n 个 int 并零初始化
Buffer::Buffer(std::size_t n) : data_(nullptr), size_(0) {
  (void)n;
}
// TODO 5：释放内存
Buffer::~Buffer() {}
// TODO 6：返回长度
std::size_t Buffer::size() const { return 0; }
// TODO 7：带边界检查的元素访问
int& Buffer::at(std::size_t i) {
  (void)i;
  static int dummy = 0;
  return dummy;
}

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
