#include <algorithm>
#include <cstddef>
#include <iostream>
#include <type_traits>
#include <utility>

class DynArray {
 public:
  explicit DynArray(std::size_t n) : data_(new int[n]{}), size_(n) {}
  ~DynArray() { delete[] data_; }

  DynArray(const DynArray& other)
      : data_(new int[other.size_]), size_(other.size_) {
    std::copy(other.data_, other.data_ + other.size_, data_);
  }

  DynArray& operator=(const DynArray& other) {
    if (this != &other) {
      int* fresh = new int[other.size_];
      std::copy(other.data_, other.data_ + other.size_, fresh);
      delete[] data_;
      data_ = fresh;
      size_ = other.size_;
    }
    return *this;
  }

  DynArray(DynArray&& other) noexcept
      : data_(other.data_), size_(other.size_) {
    other.data_ = nullptr;
    other.size_ = 0;
  }

  DynArray& operator=(DynArray&& other) noexcept {
    if (this != &other) {
      delete[] data_;
      data_ = other.data_;
      size_ = other.size_;
      other.data_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  std::size_t size() const { return size_; }
  int& operator[](std::size_t i) { return data_[i]; }
  const int& operator[](std::size_t i) const { return data_[i]; }

 private:
  int* data_;
  std::size_t size_;
};

int main() {
  DynArray a(3);
  a[0] = 1; a[1] = 2; a[2] = 3;

  DynArray b = a;                 // 深拷贝
  b[0] = 9;
  std::cout << "a[0]=" << a[0] << " b[0]=" << b[0] << '\n';

  DynArray c = std::move(b);      // 偷资源
  std::cout << "c[0]=" << c[0] << " b.size=" << b.size() << '\n';

  static_assert(std::is_nothrow_move_constructible_v<DynArray>);
  return 0;
}
