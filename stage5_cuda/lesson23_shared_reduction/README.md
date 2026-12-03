# 23 共享内存与归约（reduction）

## 为什么需要共享内存

把 1024 个数加起来，如果每个线程都写全局内存再同步，会很慢。块内线程可以通过 **shared memory**（片上、低延迟）协作：

```cpp
extern __shared__ float s[];   // 动态共享内存，启动时指定字节数
int tid = threadIdx.x;
s[tid] = 0;
for (int i = tid; i < n; i += blockDim.x) s[tid] += input[i];
__syncthreads();               // 块内屏障
for (int stride = blockDim.x/2; stride > 0; stride >>= 1) {
  if (tid < stride) s[tid] += s[tid + stride];
  __syncthreads();
}
if (tid == 0) *out = s[0];
```

- `__syncthreads()` 同步块内所有线程；不同块之间不能同步。
-  strides 方式处理任意长度 n（线程循环跨步加载）。
- 启动：`kernel<<<1, 256, 256*sizeof(float)>>>(...)` 第三个参数是动态共享内存字节数。

## 练习任务（exercise.cu）

补全 `reduce_sum` kernel 与 `gpu_sum` 主机函数。要求：

- 线程先把跨步累加结果放入共享内存；
- 树形归约后由 tid==0 写出结果；
- 主机侧检查错误、回拷单个 float。

## 验收

```bash
./build/stage5_cuda/lesson23_shared_reduction/s5_23_reduce_exercise
```
