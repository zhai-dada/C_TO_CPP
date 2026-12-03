#include <cublas_v2.h>

#include <cstdio>
#include <cstdlib>
#include <iostream>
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

std::vector<float> cublas_matvec(const std::vector<float>& A, int rows,
                                 int cols, const std::vector<float>& x) {
  float *d_A = nullptr, *d_x = nullptr, *d_y = nullptr;
  const size_t bytesA = A.size() * sizeof(float);
  CUDA_CHECK(cudaMalloc(&d_A, bytesA));
  CUDA_CHECK(cudaMalloc(&d_x, x.size() * sizeof(float)));
  CUDA_CHECK(cudaMalloc(&d_y, rows * sizeof(float)));
  CUDA_CHECK(cudaMemcpy(d_A, A.data(), bytesA, cudaMemcpyHostToDevice));
  CUDA_CHECK(cudaMemcpy(d_x, x.data(), x.size() * sizeof(float),
                        cudaMemcpyHostToDevice));

  cublasHandle_t handle = nullptr;
  CUBLAS_CHECK(cublasCreate(&handle));
  const float alpha = 1.0f, beta = 0.0f;
  // 行主序 A(rows x cols) 视为列主序 (cols x rows) 的 A^T，用 OP_T 得到 A
  CUBLAS_CHECK(cublasSgemv(handle, CUBLAS_OP_T, cols, rows, &alpha, d_A, cols,
                           d_x, 1, &beta, d_y, 1));
  CUBLAS_CHECK(cublasDestroy(handle));

  std::vector<float> y(static_cast<std::size_t>(rows));
  CUDA_CHECK(cudaMemcpy(y.data(), d_y, rows * sizeof(float),
                        cudaMemcpyDeviceToHost));
  CUDA_CHECK(cudaFree(d_A));
  CUDA_CHECK(cudaFree(d_x));
  CUDA_CHECK(cudaFree(d_y));
  return y;
}

float timed_add(const std::vector<float>& a, const std::vector<float>& b,
                std::vector<float>& out) {
  out.assign(a.size(), 0.0f);
  const int n = static_cast<int>(a.size());
  const size_t bytes = a.size() * sizeof(float);
  float *da = nullptr, *db = nullptr, *dc = nullptr;
  CUDA_CHECK(cudaMalloc(&da, bytes));
  CUDA_CHECK(cudaMalloc(&db, bytes));
  CUDA_CHECK(cudaMalloc(&dc, bytes));

  cudaStream_t s1, s2;
  CUDA_CHECK(cudaStreamCreate(&s1));
  CUDA_CHECK(cudaStreamCreate(&s2));
  CUDA_CHECK(cudaMemcpyAsync(da, a.data(), bytes, cudaMemcpyHostToDevice, s1));
  CUDA_CHECK(cudaMemcpyAsync(db, b.data(), bytes, cudaMemcpyHostToDevice, s2));

  cudaEvent_t start, stop;
  CUDA_CHECK(cudaEventCreate(&start));
  CUDA_CHECK(cudaEventCreate(&stop));
  CUDA_CHECK(cudaEventRecord(start, s1));

  constexpr int threads = 256;
  const int half = n / 2;
  const int b1 = (half + threads - 1) / threads;
  const int b2 = (n - half + threads - 1) / threads;
  vector_add<<<b1, threads, 0, s1>>>(da, db, dc, half);
  vector_add<<<b2, threads, 0, s2>>>(da + half, db + half, dc + half, n - half);

  CUDA_CHECK(cudaEventRecord(stop, s2));
  CUDA_CHECK(cudaEventSynchronize(stop));
  float ms = 0.0f;
  CUDA_CHECK(cudaEventElapsedTime(&ms, start, stop));
  CUDA_CHECK(cudaMemcpyAsync(out.data(), dc, bytes, cudaMemcpyDeviceToHost, s2));
  CUDA_CHECK(cudaStreamSynchronize(s2));

  CUDA_CHECK(cudaEventDestroy(start));
  CUDA_CHECK(cudaEventDestroy(stop));
  CUDA_CHECK(cudaStreamDestroy(s1));
  CUDA_CHECK(cudaStreamDestroy(s2));
  CUDA_CHECK(cudaFree(da));
  CUDA_CHECK(cudaFree(db));
  CUDA_CHECK(cudaFree(dc));
  return ms;
}

int main() {
  std::vector<float> A{1, 2, 3, 4, 5, 6};  // 2x3，行主序
  std::vector<float> x{1, 1, 1};
  auto y = cublas_matvec(A, 2, 3, x);
  std::cout << "A*x = " << y[0] << ", " << y[1] << '\n';

  std::vector<float> a(4096, 1.0f), b(4096, 2.0f), out;
  const float ms = timed_add(a, b, out);
  std::cout << "两条 stream 耗时 " << ms << " ms\n";
  CHECK_NEAR(y[0], 6.0f, 1e-4);
  CHECK_NEAR(y[1], 15.0f, 1e-4);
  CHECK_NEAR(out[4095], 3.0f, 1e-5);
  CHECK_REPORT();
}
