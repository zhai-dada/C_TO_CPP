#include <cstdio>
#include <cstdlib>
#include <vector>

#include "lesson_check.h"

#define CUDA_CHECK(expr)                                                      \
  do {                                                                        \
    const cudaError_t e_ = (expr);                                             \
    if (e_ != cudaSuccess) {                                                   \
      std::fprintf(stderr, "CUDA 错误 %s:%d: %s\n", __FILE__, __LINE__,        \
                   cudaGetErrorString(e_));                                    \
      std::exit(1);                                                            \
    }                                                                         \
  } while (false)

// TODO 1：c[i] = a[i] + b[i]
__global__ void vector_add(const float* a, const float* b, float* c, int n) {
  (void)a;
  (void)b;
  (void)c;
  (void)n;
}

// TODO 2：分配显存、拷贝、启动 kernel、回拷、释放
std::vector<float> add_vectors(const std::vector<float>& a,
                               const std::vector<float>& b) {
  (void)b;
  return std::vector<float>(a.size(), 0.0f);
}

int main() {
  std::vector<float> a(1000, 1.0f), b(1000, 2.0f);
  auto c = add_vectors(a, b);
  CHECK_EQ(c.size(), 1000u);
  CHECK_NEAR(c[0], 3.0f, 1e-6);
  CHECK_NEAR(c[999], 3.0f, 1e-6);

  std::vector<float> s(257, 0.5f), t(257, 0.25f);
  auto u = add_vectors(s, t);
  CHECK_NEAR(u[256], 0.75f, 1e-6);

  CHECK_REPORT();
}
