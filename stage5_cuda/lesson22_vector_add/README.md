# 22 全局内存与向量加法：cudaMalloc / cudaMemcpy / 错误检查

## Host / Device 内存不能混用

普通 `std::vector` 在主机内存，kernel 访问的是设备显存：

```cpp
float *da, *db, *dc;
cudaMalloc(&da, n * sizeof(float));
cudaMemcpy(da, a.data(), bytes, cudaMemcpyHostToDevice);
vector_add<<<blocks, 256>>>(da, db, dc, n);
cudaMemcpy(out.data(), dc, bytes, cudaMemcpyDeviceToHost);
cudaFree(da); ...
```

CUDA API 调用**总是返回错误码**，且错误可能异步暴露。养成习惯：

```cpp
#define CUDA_CHECK(expr) do {                                   \
  cudaError_t e_ = (expr);                                      \
  if (e_ != cudaSuccess) { /* 打印 cudaGetErrorString(e_) */ }   \
} while (false)
```

kernel 启动后另用 `cudaGetLastError()` 捕获启动错误。

## 练习任务（exercise.cu）

补全：

- `vector_add` kernel：`c[i] = a[i] + b[i]`。
- `add_vectors`：分配显存、拷贝、启动 kernel、回拷、释放；用 `CUDA_CHECK` 检查每步。

## 验收

```bash
./build/stage5_cuda/lesson22_vector_add/s5_22_vecadd_exercise
```
