// CUDA 推理后端：实现与 capstone::Mlp 完全相同的 4->8->2 前向。
// 通过 extern "C" 暴露给 C++ 侧的 Agent 工具调用。
#include <cuda_runtime.h>

#include <vector>

#include "capstone/capstone.h"

#define RET_IF_CUDA_ERROR(expr)                                              \
  do {                                                                       \
    const cudaError_t e_ = (expr);                                            \
    if (e_ != cudaSuccess) return -2;                                         \
  } while (false)

__global__ void matvec_bias(const float* w, const float* bias, int rows,
                            int cols, const float* x, float* y) {
  const int r = blockIdx.x * blockDim.x + threadIdx.x;
  if (r >= rows) return;
  float sum = bias[r];
  for (int c = 0; c < cols; ++c) sum += w[r * cols + c] * x[c];
  y[r] = sum;
}

__global__ void relu_kernel(float* x, int n) {
  const int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) x[i] = fmaxf(x[i], 0.0f);
}

__global__ void softmax_kernel(float* x) {
  const float m = fmaxf(x[0], x[1]);
  const float e0 = expf(x[0] - m);
  const float e1 = expf(x[1] - m);
  const float sum = e0 + e1;
  x[0] = e0 / sum;
  x[1] = e1 / sum;
}

extern "C" int cuda_mlp_forward(const float* input, int n, float* out) {
  if (n != 4 || input == nullptr || out == nullptr) return -1;

  // 与 capstone::Mlp 使用相同的固定种子，保证 CPU/GPU 结果一致
  const capstone::Tensor w1 = capstone::random_weights(4, 8, 42);
  const capstone::Tensor w2 = capstone::random_weights(8, 2, 7);
  // CPU 侧 w1(i,j) 按行存；GPU kernel 按输出行读取，需转置成 (8x4)/(2x8)
  std::vector<float> w1_t(w1.data.size());
  for (int i = 0; i < 4; ++i) {
    for (int j = 0; j < 8; ++j) w1_t[j * 4 + i] = w1.at(i, j);
  }
  std::vector<float> w2_t(w2.data.size());
  for (int i = 0; i < 8; ++i) {
    for (int j = 0; j < 2; ++j) w2_t[j * 8 + i] = w2.at(i, j);
  }
  const std::vector<float> b1(8, 0.1f);
  const std::vector<float> b2(2, -0.1f);

  float *d_w1 = nullptr, *d_w2 = nullptr, *d_b1 = nullptr, *d_b2 = nullptr;
  float *d_in = nullptr, *d_h = nullptr, *d_o = nullptr;
  RET_IF_CUDA_ERROR(cudaMalloc(&d_w1, w1.data.size() * sizeof(float)));
  RET_IF_CUDA_ERROR(cudaMalloc(&d_w2, w2.data.size() * sizeof(float)));
  RET_IF_CUDA_ERROR(cudaMalloc(&d_b1, b1.size() * sizeof(float)));
  RET_IF_CUDA_ERROR(cudaMalloc(&d_b2, b2.size() * sizeof(float)));
  RET_IF_CUDA_ERROR(cudaMalloc(&d_in, 4 * sizeof(float)));
  RET_IF_CUDA_ERROR(cudaMalloc(&d_h, 8 * sizeof(float)));
  RET_IF_CUDA_ERROR(cudaMalloc(&d_o, 2 * sizeof(float)));

  RET_IF_CUDA_ERROR(cudaMemcpy(d_w1, w1_t.data(), w1_t.size() * sizeof(float),
                               cudaMemcpyHostToDevice));
  RET_IF_CUDA_ERROR(cudaMemcpy(d_w2, w2_t.data(), w2_t.size() * sizeof(float),
                               cudaMemcpyHostToDevice));
  RET_IF_CUDA_ERROR(cudaMemcpy(d_b1, b1.data(), b1.size() * sizeof(float),
                               cudaMemcpyHostToDevice));
  RET_IF_CUDA_ERROR(cudaMemcpy(d_b2, b2.data(), b2.size() * sizeof(float),
                               cudaMemcpyHostToDevice));
  RET_IF_CUDA_ERROR(cudaMemcpy(d_in, input, 4 * sizeof(float),
                               cudaMemcpyHostToDevice));

  matvec_bias<<<1, 8>>>(d_w1, d_b1, 8, 4, d_in, d_h);
  relu_kernel<<<1, 8>>>(d_h, 8);
  matvec_bias<<<1, 2>>>(d_w2, d_b2, 2, 8, d_h, d_o);
  softmax_kernel<<<1, 1>>>(d_o);
  RET_IF_CUDA_ERROR(cudaGetLastError());

  RET_IF_CUDA_ERROR(cudaMemcpy(out, d_o, 2 * sizeof(float),
                               cudaMemcpyDeviceToHost));

  cudaFree(d_w1);
  cudaFree(d_w2);
  cudaFree(d_b1);
  cudaFree(d_b2);
  cudaFree(d_in);
  cudaFree(d_h);
  cudaFree(d_o);
  return 0;
}
