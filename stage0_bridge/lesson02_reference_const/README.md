# 02 引用与 const：告别裸指针传参

## C 的做法

```c
void increment(int *p) { if (p) ++*p; }
int sum(const int *p, size_t n);
```

调用方要关心指针是否为空、是否要加 `&`。C++ 提供**引用**：必须绑定对象、不能为空、不能重新绑定，语义上就是"别名"。

```cpp
void increment(int& x) { ++x; }          // 调用：increment(v);
int sum(const std::vector<int>& v);       // const& 避免拷贝，又禁止修改
const int& max_element(const std::vector<int>& v);
```

## 规则

- `T&` 只能绑定左值；`const T&` 可绑定临时量并延长其生命周期。
- `const` 有"顶层/底层"之分：`int* const p`（指针本身不能改）vs `const int* p`（指向的值不能改）。
- `constexpr` 要求编译期可求值，比 C 的 `const` 更严格。

```cpp
constexpr int square(int x) { return x * x; }
static_assert(square(5) == 25);  // 编译期断言
```

## 练习任务（exercise.cpp）

补全：

- `increment(int&)`：把引用指向的值加一。
- `sum(const std::vector<int>&)`：用 const 引用遍历求和。
- `max_element(const std::vector<int>&)`：返回最大元素的 **const 引用**；空容器抛 `std::invalid_argument`。
- `sum_pointer(const int*, std::size_t)`：C 风格对照实现。
- `square`：constexpr 平方。

## 验收

```bash
./build/stage0_bridge/lesson02_reference_const/s0_02_ref_exercise
```

目标：`[ PASS ] N/N 项检查通过`。
