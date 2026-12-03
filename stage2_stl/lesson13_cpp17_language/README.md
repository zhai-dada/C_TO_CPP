# 13 C++17 语言级新特性

本课只讲**语言层**的四个改动，模板层的 `if constexpr` / fold 放到 Stage 3。

## 1. 结构化绑定

```cpp
std::pair<int, int> p = min_max(v);
auto [lo, hi] = p;               // 直接展开
for (auto [key, value] : map) { ... }
```

## 2. inline 变量

C++ 之前头文件里的全局变量定义放进多个 .cpp 会违反 ODR，只能用 `extern` 声明 + 一个 .cpp 定义。C++17 允许：

```cpp
inline constexpr int kMagic = 42;   // 头文件里定义，多个 TU 共享同一实体
```

## 3. `[[nodiscard]]`

标注返回值不应被忽略，编译器会警告：`[[nodiscard]] int compute();`

## 4. 保证复制消除（guaranteed copy elision）

C++17 起，用 prvalue 初始化对象时**不要求**拷贝/移动构造存在：

```cpp
struct NoMove {
  explicit NoMove(int v) : value(v) {}
  NoMove(const NoMove&) = delete;
  NoMove(NoMove&&) = delete;
};
NoMove make(int v) { return NoMove(v); }   // C++14 编译失败，C++17 合法
```

## 练习任务（exercise.cpp）

补全 `min_max`（返回最小/最大值对）、`make_no_move`、`twice`（带 `[[nodiscard]]`）。在 main 里用结构化绑定展开 `min_max` 的结果。

## 验收

```bash
./build/stage2_stl/lesson13_cpp17_language/s2_13_lang_exercise
```
