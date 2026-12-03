# 24 streams、events 与 cuBLAS

## 流（stream）

默认流串行执行。不同 stream 中的 kernel 可以重叠执行，并把 H2D 拷贝、计算、D2H 拷贝流水化：

```cpp
cudaStream_t s1, s2;
cudaStreamCreate(&s1);
cudaStreamCreate(&s2);
vector_add<<<blocks, 256, 0, s1>>>(da, db, dc, half);
vector_add<<<blocks, 256, 0, s2>>>(da + half, db + half, dc + half, half);
cudaStreamSynchronize(s2);
```

## 事件（event）

`cudaEvent` 用于测量 GPU 侧耗时（比主机 `chrono` 更准）：

```cpp
cudaEventRecord(start, s1);
// ... kernel ...
cudaEventRecord(stop, s2);
cudaEventSynchronize(stop);
cudaEventElapsedTime(&ms, start, stop);
```

## cuBLAS

手写矩阵乘法容易出错，cuBLAS 提供高度优化的 GEMM/GEMV。注意 **cuBLAS 默认列主序**：行主序矩阵 A(m×n) 传入时，用 `CUBLAS_OP_T` 并按 (n, m)、lda=n 调用 `cublasSgemv`。

## 练习任务（exercise.cu）

补全：

- `cublas_matvec(A, rows, cols, x)`：用 `cublasSgemv` 算 `y = A*x`。
- `timed_add(a, b, out)`：用两条 stream 各算一半，用 event 计时，返回毫秒数。

## 验收

```bash
./build/stage5_cuda/lesson24_streams_cublas/s5_24_stream_exercise
```
