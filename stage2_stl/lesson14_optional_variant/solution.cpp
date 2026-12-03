#include <algorithm>
#include <any>
#include <cstddef>
#include <filesystem>
#include <optional>
#include <string>
#include <string_view>
#include <variant>

#include "lesson_check.h"

std::optional<int> parse_int(const std::string& s) {
  try {
    std::size_t pos = 0;
    int value = std::stoi(s, &pos);
    if (pos == s.size()) return value;
    return std::nullopt;
  } catch (...) {
    return std::nullopt;
  }
}

std::variant<int, std::string> parse_value(const std::string& s) {
  if (auto n = parse_int(s)) return *n;
  return s;
}

std::any make_any(int v) { return v; }

std::size_t count_digits(std::string_view sv) {
  return static_cast<std::size_t>(std::count_if(sv.begin(), sv.end(), [](char c) {
    return c >= '0' && c <= '9';
  }));
}

bool file_exists(const std::string& p) {
  std::error_code ec;
  return std::filesystem::exists(p, ec);
}

std::byte set_bit(std::byte b, unsigned bit) {
  return b | (std::byte{1} << bit);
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
