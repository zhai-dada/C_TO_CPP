#pragma once

// 轻量断言框架：不依赖 NDEBUG，练习桩返回默认值时断言会失败，
// 填空正确后变绿。计数与打印加锁，可在多线程 CHECK 中使用。
#include <atomic>
#include <cmath>
#include <iostream>
#include <mutex>
#include <sstream>
#include <string>

namespace lesson_check {

inline std::atomic<int>& failures() {
  static std::atomic<int> n{0};
  return n;
}
inline std::atomic<int>& checks() {
  static std::atomic<int> n{0};
  return n;
}
inline std::mutex& output_mutex() {
  static std::mutex m;
  return m;
}

inline void pass() { checks().fetch_add(1, std::memory_order_relaxed); }

inline void fail(const char* file, int line, const std::string& expr,
                 const std::string& detail) {
  checks().fetch_add(1, std::memory_order_relaxed);
  failures().fetch_add(1, std::memory_order_relaxed);
  std::lock_guard<std::mutex> lock(output_mutex());
  std::cerr << "  [FAIL] " << file << ':' << line << ": " << expr;
  if (!detail.empty()) std::cerr << " -> " << detail;
  std::cerr << '\n';
}

template <typename A, typename B>
void check_eq(const char* file, int line, const char* expr, const A& a,
              const B& b) {
  if (a == b) {
    pass();
    return;
  }
  std::ostringstream os;
  os << "实际 " << a << "，期望 " << b;
  fail(file, line, expr, os.str());
}

inline void check_near(const char* file, int line, const char* expr, double a,
                       double b, double eps) {
  const bool na = std::isnan(a), nb = std::isnan(b);
  if ((na && nb) || (!na && !nb && std::fabs(a - b) <= eps)) {
    pass();
    return;
  }
  std::ostringstream os;
  os << "实际 " << a << "，期望 " << b << "（容差 " << eps << '）';
  fail(file, line, expr, os.str());
}

}  // namespace lesson_check

#define CHECK(cond)                                                     \
  do {                                                                  \
    if (cond) {                                                         \
      ::lesson_check::pass();                                           \
    } else {                                                            \
      ::lesson_check::fail(__FILE__, __LINE__, #cond, "");              \
    }                                                                   \
  } while (false)

#define CHECK_EQ(actual, expected)                                       \
  do {                                                                   \
    ::lesson_check::check_eq(__FILE__, __LINE__, #actual " == " #expected, \
                             (actual), (expected));                      \
  } while (false)

#define CHECK_NEAR(actual, expected, eps)                                 \
  do {                                                                    \
    ::lesson_check::check_near(__FILE__, __LINE__, #actual " ~= " #expected, \
                               static_cast<double>(actual),               \
                               static_cast<double>(expected), (eps));     \
  } while (false)

// 放在 main 末尾：打印汇总并按失败数决定退出码
#define CHECK_REPORT()                                                       \
  do {                                                                       \
    const int _failed = ::lesson_check::failures().load();                   \
    const int _total = ::lesson_check::checks().load();                      \
    std::cout << (_failed == 0 ? "[ PASS ] " : "[ FAIL ] ")                 \
              << (_total - _failed) << '/' << _total << " 项检查通过\n";     \
    return _failed == 0 ? 0 : 1;                                            \
  } while (false)
