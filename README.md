# C → C++17 → GPU → 小模型 Agent

从 C / 嵌入式背景出发的 C++17 实战课程。目标不是"看完语法"，而是最终能写出一个**用小模型做推理 + 工具调用**的 Agent，并理解 GPU 并行编程。

## 环境

- g++ 11.4（C++17）、CMake 3.22.1
- CUDA 12.8 / nvcc，RTX 4090（sm_89）
- 所有课程均离线可跑，不下载模型、不依赖网络

## 构建与测试

```bash
cmake -S . -B build -DENABLE_CUDA=ON
cmake --build build -j"$(nproc)"
ctest --test-dir build --output-on-failure
```

没有 GPU 或没装 nvcc 时用 `-DENABLE_CUDA=OFF`，纯 C++ 课程照常构建和测试。
覆盖 CUDA 架构用 `-DCMAKE_CUDA_ARCHITECTURES=80`（默认 89，对应 RTX 4090）。

## 每课怎么用

每个 `lessonNN_*/` 目录固定四个文件：

| 文件 | 作用 |
|---|---|
| `README.md` | 中文讲解、C 语言对照、练习任务、验收标准 |
| `demo.cpp` / `demo.cu` | 完整可运行示例，先读它 |
| `exercise.cpp` / `.cu` | 函数桩 + 断言，编译通过但断言红，你来填空 |
| `solution.cpp` / `.cu` | 参考答案，卡住时再看 |

练习流程：

1. 读本课 README 和 demo；
2. 打开 `exercise.cpp`，按 TODO 补全函数；
3. 编译运行，目标是最后打印 `[ PASS ] N/N 项检查通过`，退出码 0；
4. 对照 `solution.cpp` 复盘。

断言宏在 `include/lesson_check.h`：`CHECK`、`CHECK_EQ`、`CHECK_NEAR`、`CHECK_REPORT`。CTest 只把 `demo` 和 `solution` 注册为必绿，`exercise` 填完前不会让测试变红。

## 路线图（27 课）

| 阶段 | 课 | 主题 |
|---|---|---|
| 0 过渡 | 01–04 | 编译模型、引用与 const、auto/初始化/nullptr、函数 |
| 1 面向对象 | 05–09 | 类与封装、移动语义与 Rule of Five、RAII 智能指针、继承多态、运算符重载 |
| 2 STL/C++17 | 10–14 | 容器、算法、lambda、C++17 语言特性、optional/variant/string_view |
| 3 模板 | 15–17 | 模板基础、变长模板与 fold、type_traits 与 if constexpr |
| 4 并发 | 18–20 | thread/mutex、condition_variable/atomic、future/内存序 |
| 5 CUDA | 21–24 | kernel 与线程模型、向量加法、共享内存归约、streams/cuBLAS |
| 6 Agent | 25–27 | Tensor 与 CPU 推理、ReAct 工具调用循环、CUDA 推理集成 |

## 目录

```
cmake/           CMake 辅助宏
include/         公共头文件（断言框架、capstone 接口）
stage0_bridge/   C → C++ 思维转换
stage1_oop/      面向对象与 RAII
stage2_stl/      STL 与 C++17
stage3_templates/ 模板与泛型
stage4_concurrency/ 并发
stage5_cuda/     CUDA 并行编程
stage6_agent/    小模型 Agent（最终工程）
```

## Git

每个阶段一个本地提交，便于回退和对照：scaffold → stage0 → ... → stage6。不会自动 push。
