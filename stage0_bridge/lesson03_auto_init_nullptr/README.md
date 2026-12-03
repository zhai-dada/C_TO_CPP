# 03 统一初始化、auto、decltype、nullptr

## 为什么这些对嵌入式工程师有用

- `nullptr` 是类型安全的空指针常量，不会像 `NULL`（通常是 `0`）那样误匹配整数重载。
- `auto` 让复杂迭代器/模板类型不再需要手写，避免过度显式类型转换。
- 统一初始化 `{}` 禁止窄化转换：`int x{3.5};` 直接编译错误；`int x(3.5)` 却会静默截断。
- `decltype` 用于"取表达式的类型"，泛型代码里常见。

```cpp
int a(3.5);     // C 风格：a == 3，静默截断
int b{3.5};     // C++：编译错误（narrowing）
auto n = v.size();                // std::size_t，不用手写类型
decltype(v.size()) m = v.size();  // 同样得到 std::size_t
```

## 重载陷阱

```cpp
int pick(int);    // 返回 2
int pick(int*);   // 返回 1
pick(NULL);       // NULL 是 0，精确匹配 int -> 返回 2（可能不是你想要的）
pick(nullptr);    // 只能匹配 int* -> 返回 1
```

## 练习任务（exercise.cpp）

补全：

- `make_range(int n)`：返回 `{0, 1, ..., n-1}`，用统一初始化与 `reserve/push_back`。
- `half(int x)`：用 `auto` 局部变量实现除以 2 返回 double。
- `pick(int*)` 返回 1、`pick(int)` 返回 2，验证 `nullptr` 选择正确的重载。
- `element_type_size(const std::vector<int>&)`：用 `decltype(v.size())` 声明变量并返回其大小。

## 验收

```bash
./build/stage0_bridge/lesson03_auto_init_nullptr/s0_03_auto_exercise
```
