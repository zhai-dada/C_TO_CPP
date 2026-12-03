# 27 集成：CUDA 推理后端 + 小模型 Agent

## 把 GPU 变成后端选项

最终工程不绑定某个推理引擎，而是分层：

```
Agent (ReAct 循环)
  └── ToolRegistry
        └── mlp_forward   →  mlp_backend_forward()
                                 ├── USE_CUDA: cuda_mlp_forward()  (GPU)
                                 └── 否则:     capstone::Mlp      (CPU 回退)
```

`cuda_mlp.cu` 用 `extern "C"` 暴露 `int cuda_mlp_forward(const float*, int n, float* out)`，与 `capstone::Mlp` 使用相同的固定权重，因此 CPU/GPU 结果应当一致。CMake 在检测到 CUDA 时给三个目标加 `USE_CUDA=1` 并链接 `cuda_mlp`；`-DENABLE_CUDA=OFF` 时自动回退 CPU，工程仍可完整构建。

## 练习任务（exercise.cpp）

补全：

- `mlp_backend_forward`：有 `USE_CUDA` 时调用 `cuda_mlp_forward`，否则调用 `capstone::Mlp`。
- `tool_mlp_gpu`：解析参数并格式化 `p0=..., p1=...`。
- `make_gpu_registry` / `run_gpu_agent`：注册工具并跑 Agent。

## 验收

```bash
./build/stage6_agent/lesson27_cuda_agent/s6_27_cuda_exercise
```

应看到 GPU 结果与 CPU 结果一致；`ENABLE_CUDA=OFF` 构建也能通过同一套测试。
