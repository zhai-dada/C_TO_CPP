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

__global__ void reduce_sum(const float* in, float* out, int n) {
  extern __shared__ float s[];
  const int tid = threadIdx.x;
  s[tid] = 0.0f;
  for (int i = tid; i < n; i += blockDim.x) s[tid] += in[i];
  __syncthreads();

  for (int stride = blockDim.x / 2; stride > 0; stride >>= 1) {
    if (tid < stride) s[tid] += s[tid + stride];
    __syncthreads();
  }
  if (tid == 0) *out = s[0];
}

float gpu_sum(const std::vector<float>& v) {
  const std::size_t bytes = v.size() * sizeof(float);
  float *d_in = nullptr, *d_out = nullptr;
  CUDA_CHECK(cudaMalloc(&d_in, bytes));
  CUDA_CHECK(cudaMalloc(&d_out, sizeof(float)));
  CUDA_CHECK(cudaMemcpy(d_in, v.data(), bytes, cudaMemcpyHostToDevice));

  constexpr int threads = 256;
  reduce_sum<<<1, threads, threads * sizeof(float)>>>(d_in, d_out,
                                                       static_cast<int>(v.size()));
  CUDA_CHECK(cudaGetLastError());

  float result = 0.0f;
  CUDA_CHECK(cudaMemcpy(&result, d_out, sizeof(float), cudaMemcpyDeviceToHost));
  CUDA_CHECK(cudaFree(d_in));
  CUDA_CHECK(cudaFree(d_out));
  return result;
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
