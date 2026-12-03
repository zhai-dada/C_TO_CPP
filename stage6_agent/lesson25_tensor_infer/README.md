# 25 Tensor 与 CPU 小模型推理

## 从裸数组到 Tensor

C 写法：

```c
float w[4][8];
for (int i = 0; i < 4; ++i) for (int j = 0; j < 8; ++j) ...
```

C++ 把形状和数据绑在一起，`include/capstone/capstone.h` 里：

```cpp
struct Tensor {
  std::size_t rows, cols;
  std::vector<float> data;
  float& at(std::size_t r, std::size_t c);
};
Tensor matmul(const Tensor& a, const Tensor& b);
Tensor relu(const Tensor& x);
std::vector<float> softmax(const std::vector<float>& x);
```

一个固定权重的 4→8→2 小 MLP：

```cpp
class Mlp {
 public:
  std::vector<float> forward(const std::vector<float>& input) const;
};
```

权重用 `std::mt19937(seed)` + `uniform_real_distribution` 生成，保证可复现；softmax 输出两个概率，和为 1。

## 练习任务（exercise.cpp）

补全：

- `matmul_exercise` / `relu_exercise` / `softmax_exercise`：转发到 capstone 实现。
- `mlp_forward`：构造 `capstone::Mlp` 并 forward。

## 验收

```bash
./build/stage6_agent/lesson25_tensor_infer/s6_25_tensor_exercise
```
