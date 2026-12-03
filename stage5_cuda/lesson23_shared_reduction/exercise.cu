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

// TODO 1：跨步加载到共享内存，树形归约，tid==0 写结果
__global__ void reduce_sum(const float* in, float* out, int n) {
  (void)in;
  (void)out;
  (void)n;
}

// TODO 2：分配、传输、按 1 个 block / 256 线程启动、回拷、释放
float gpu_sum(const std::vector<float>& v) {
  (void)v;
  return 0.0f;
}

int main() {
  std::vector<float> v(1024, 1.0f);
  CHECK_NEAR(gpu_sum(v), 1024.0f, 1e-3);
  std::vector<float> w{1, 2, 3, 4};
  CHECK_NEAR(gpu_sum(w), 10.0f, 1e-4);
  std::vector<float> u(1000, 0.5f);
  CHECK_NEAR(gpu_sum(u), 500.0f, 1e-3);

  CHECK_REPORT();
}
