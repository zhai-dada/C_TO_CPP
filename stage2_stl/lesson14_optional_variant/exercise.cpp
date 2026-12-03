#include <algorithm>
#include <any>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

#include "lesson_check.h"

// TODO 1：纯数字串返回整数，否则 nullopt（注意用 error_code/try-catch 避免异常）
std::optional<int> parse_int(const std::string& s) {
  (void)s;
  return std::nullopt;
}

// TODO 2：数字返回 int，否则返回字符串
std::variant<int, std::string> parse_value(const std::string& s) {
  (void)s;
  return 0;
}

// TODO 3：把 int 装进 std::any
std::any make_any(int v) {
  (void)v;
  return {};
}

// TODO 4：统计数字字符个数
std::size_t count_digits(std::string_view sv) {
  (void)sv;
  return 0;
}

// TODO 5：用 filesystem::exists 的 error_code 重载
bool file_exists(const std::string& p) {
  (void)p;
  return false;
}

// TODO 6：置位
std::byte set_bit(std::byte b, unsigned bit) {
  (void)b;
  (void)bit;
  return std::byte{0};
}

int main() {
  auto n = parse_int("42");
  CHECK(n.has_value());
  CHECK_EQ(*n, 42);
  CHECK(!parse_int("oops").has_value());

  auto v1 = parse_value("123");
  CHECK_EQ(std::get<int>(v1), 123);
  auto v2 = parse_value("hi");
  CHECK_EQ(std::get<std::string>(v2), std::string("hi"));

  std::any a = make_any(7);
  CHECK_EQ(std::any_cast<int>(a), 7);

  CHECK_EQ(count_digits("a1b22"), 3u);
  CHECK(file_exists("/tmp"));

  CHECK_EQ(std::to_integer<int>(set_bit(std::byte{0}, 3)), 8);
  CHECK_REPORT();
}
