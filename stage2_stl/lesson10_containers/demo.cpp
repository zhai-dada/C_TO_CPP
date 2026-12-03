#include <array>
#include <iostream>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>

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
  for (int x : make_evens(4)) std::cout << x << ' ';
  std::cout << '\n';

  std::map<std::string, int> m{{"a", 1}, {"b", 2}};
  std::cout << "sum_map = " << sum_map(m) << '\n';
  std::cout << "fill_array[1] = " << fill_array(7)[1] << '\n';
  std::cout << "concat = " << concat({"a", "b", "c"}) << '\n';
  return 0;
}
