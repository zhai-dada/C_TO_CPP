#include <array>
#include <cstddef>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

#include "lesson_check.h"

std::vector<int> make_evens(int n) {
  std::vector<int> v;
  v.reserve(static_cast<std::size_t>(n));
  for (int i = 1; i <= n; ++i) v.push_back(2 * i);
  return v;
}

int sum_map(const std::map<std::string, int>& m) {
  int total = 0;
  for (const auto& kv : m) total += kv.second;
  return total;
}

std::size_t count_key(const std::unordered_map<std::string, int>& m,
                      const std::string& key) {
  return m.count(key);
}

std::array<int, 3> fill_array(int v) { return {v, v, v}; }

std::string concat(const std::vector<std::string>& parts) {
  std::string out;
  for (const auto& s : parts) out += s;
  return out;
}

int main() {
  auto evens = make_evens(4);
  CHECK_EQ(evens.size(), 4u);
  CHECK_EQ(evens[0], 2);
  CHECK_EQ(evens[3], 8);

  std::map<std::string, int> m{{"a", 1}, {"b", 2}};
  CHECK_EQ(sum_map(m), 3);

  std::unordered_map<std::string, int> um{{"x", 5}};
  CHECK_EQ(count_key(um, "x"), 1u);
  CHECK_EQ(count_key(um, "y"), 0u);

  auto arr = fill_array(7);
  CHECK_EQ(arr.size(), 3u);
  CHECK_EQ(arr[1], 7);

  std::vector<std::string> parts{"a", "b", "c"};
  CHECK_EQ(concat(parts), std::string("abc"));

  CHECK_REPORT();
}
