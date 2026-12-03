# 21 CUDA 入门：kernel 与线程模型

## 执行模型

CUDA 把计算交给大量轻量线程：

```
grid
 └── block (threadIdx.x, threadIdx.y, threadIdx.z)
      └── thread
```

每个线程用 `blockIdx.x * blockDim.x + threadIdx.x` 计算自己的全局索引：

```cpp
__global__ void fill_index(int* out, int n) {
  int i = blockIdx.x * blockDim.x + threadIdx.x;
  if (i < n) out[i] = i;
}

int n = 8, threads = 256;
int blocks = (n + threads - 1) / threads;   // 向上取整
fill_index<<<blocks, threads>>>(d_out, n);
```

- `__global__`：主机调用、设备执行；通过 `<<<网格, 块>>>` 启动，异步返回。
- `__device__`：只能设备调用；`__host__`（默认）：主机调用。
- host 与 device 内存分离，必须用 `cudaMalloc` / `cudaMemcpy` / `cudaFree`。
- 网格/块配置写错越界访问是常见 bug，务必加 `if (i < n)` 边界检查。

## 练习任务（exercise.cu）

补全 `double_kernel`：让第 i 个线程写 `out[i] = i * 2`。`run_double` 已写好内存分配、启动与回拷（含 `cudaGetLastError` 检查）。

## 验收

```bash
./build/stage5_cuda/lesson21_kernel_threads/s5_21_kernel_exercise
```
