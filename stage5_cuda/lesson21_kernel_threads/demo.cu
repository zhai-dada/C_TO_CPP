#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <vector>

#include "lesson_check.h"

// 演示线程索引：每个线程打印自己的 block 与 thread 编号
__global__ void print_ids() {
  if (threadIdx.x < 2) {
    printf("block %d thread %d global %d\n", blockIdx.x, threadIdx.x,
           blockIdx.x * blockDim.x + threadIdx.x);
  }
}

__global__ void fill_index(int* out, int n) {
  const int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) out[i] = i;
}

int main() {
  print_ids<<<2, 4>>>();
  cudaDeviceSynchronize();

  constexpr int n = 8;
  int* d_out = nullptr;
  cudaMalloc(&d_out, n * sizeof(int));
  constexpr int threads = 256;
  const int blocks = (n + threads - 1) / threads;
  fill_index<<<blocks, threads>>>(d_out, n);

  std::vector<int> host(n);
  cudaMemcpy(host.data(), d_out, n * sizeof(int), cudaMemcpyDeviceToHost);
  cudaFree(d_out);

  for (int x : host) std::cout << x << ' ';
  std::cout << '\n';
  CHECK_EQ(host[5], 5);
  CHECK_REPORT();
}
