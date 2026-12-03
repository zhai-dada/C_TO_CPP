# 15 函数模板与类模板

## C 的宏 vs C++ 模板

```c
#define MAX(a,b) ((a) > (b) ? (a) : (b))   // 副作用：MAX(i++, j) 会自增两次
```

模板是**类型安全**的代码生成机制，编译期实例化，参数只求值一次。

```cpp
template <typename T>
T max_value(T a, T b) { return a > b ? a : b; }

template <typename T>
class Stack { /* ... */ };
```

- `template <typename T>` 也可写 `template <class T>`，等价。
- 模板定义通常必须放在头文件里（实例化需要看到完整定义）。
- 特化：`template <> ...` 为某个具体类型定制实现。

## 练习任务（exercise.cpp）

补全：

- `max_value<T>`：返回较大值。
- `Stack<T>` 的 `push/pop/size`（底层 `std::vector<T>`）。
- `type_name<T>()` 的 `int` 与 `double` 特化，分别返回 `"int"` / `"double"`。

## 验收

```bash
./build/stage3_templates/lesson15_templates/s3_15_template_exercise
```
