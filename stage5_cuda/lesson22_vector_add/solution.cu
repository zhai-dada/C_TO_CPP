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

__global__ void vector_add(const float* a, const float* b, float* c, int n) {
  const int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) c[i] = a[i] + b[i];
}

std::vector<float> add_vectors(const std::vector<float>& a,
                               const std::vector<float>& b) {
  const int n = static_cast<int>(a.size());
  const std::size_t bytes = a.size() * sizeof(float);
  float *da = nullptr, *db = nullptr, *dc = nullptr;
  CUDA_CHECK(cudaMalloc(&da, bytes));
  CUDA_CHECK(cudaMalloc(&db, bytes));
  CUDA_CHECK(cudaMalloc(&dc, bytes));
  CUDA_CHECK(cudaMemcpy(da, a.data(), bytes, cudaMemcpyHostToDevice));
  CUDA_CHECK(cudaMemcpy(db, b.data(), bytes, cudaMemcpyHostToDevice));

  constexpr int threads = 256;
  const int blocks = (n + threads - 1) / threads;
  vector_add<<<blocks, threads>>>(da, db, dc, n);
  CUDA_CHECK(cudaGetLastError());

  std::vector<float> out(a.size());
  CUDA_CHECK(cudaMemcpy(out.data(), dc, bytes, cudaMemcpyDeviceToHost));
  CUDA_CHECK(cudaFree(da));
  CUDA_CHECK(cudaFree(db));
  CUDA_CHECK(cudaFree(dc));
  return out;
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
