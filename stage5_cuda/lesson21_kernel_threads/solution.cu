#include <cstdio>
#include <vector>

#include "lesson_check.h"

__global__ void double_kernel(int* out, int n) {
  const int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) out[i] = i * 2;
}

std::vector<int> run_double(int n) {
  int* d_out = nullptr;
  cudaMalloc(&d_out, n * sizeof(int));
  constexpr int threads = 256;
  const int blocks = (n + threads - 1) / threads;
  double_kernel<<<blocks, threads>>>(d_out, n);

  const cudaError_t err = cudaGetLastError();
  if (err != cudaSuccess) {
    std::fprintf(stderr, "kernel 启动失败: %s\n", cudaGetErrorString(err));
  }

  std::vector<int> host(n, -1);
  cudaMemcpy(host.data(), d_out, n * sizeof(int), cudaMemcpyDeviceToHost);
  cudaFree(d_out);
  return host;
}

int main() {
  auto v = run_double(8);
  CHECK_EQ(v.size(), 8u);
  CHECK_EQ(v[0], 0);
  CHECK_EQ(v[5], 10);
  CHECK_EQ(v[7], 14);

  auto w = run_double(300);
  CHECK_EQ(w[255], 510);
  CHECK_EQ(w[299], 598);

  CHECK_REPORT();
}
