#include <cublas_v2.h>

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

#define CUBLAS_CHECK(expr)                                                    \
  do {                                                                        \
    const cublasStatus_t s_ = (expr);                                          \
    if (s_ != CUBLAS_STATUS_SUCCESS) {                                         \
      std::fprintf(stderr, "cuBLAS 错误 %s:%d: %d\n", __FILE__, __LINE__,      \
                   static_cast<int>(s_));                                      \
      std::exit(1);                                                            \
    }                                                                         \
  } while (false)

__global__ void vector_add(const float* a, const float* b, float* c, int n) {
  const int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) c[i] = a[i] + b[i];
}

// TODO 1：用 cublasSgemv 计算 y = A*x（行主序矩阵注意 OP_T）
std::vector<float> cublas_matvec(const std::vector<float>& A, int rows,
                                 int cols, const std::vector<float>& x) {
  (void)A;
  (void)cols;
  (void)x;
  return std::vector<float>(static_cast<std::size_t>(rows), 0.0f);
}

// TODO 2：两条 stream 各算一半，event 计时，结果写入 out
float timed_add(const std::vector<float>& a, const std::vector<float>& b,
                std::vector<float>& out) {
  (void)a;
  (void)b;
  out.assign(a.size(), 0.0f);
  return 0.0f;
}

int main() {
  std::vector<float> A{1, 2, 3, 4, 5, 6};
  std::vector<float> x{1, 1, 1};
  auto y = cublas_matvec(A, 2, 3, x);
  CHECK_EQ(y.size(), 2u);
  CHECK_NEAR(y[0], 6.0f, 1e-4);
  CHECK_NEAR(y[1], 15.0f, 1e-4);

  std::vector<float> a(4096, 1.0f), b(4096, 2.0f), out;
  const float ms = timed_add(a, b, out);
  CHECK_EQ(out.size(), 4096u);
  CHECK_NEAR(out[0], 3.0f, 1e-5);
  CHECK_NEAR(out[4095], 3.0f, 1e-5);
  CHECK(ms >= 0.0f);

  CHECK_REPORT();
}
