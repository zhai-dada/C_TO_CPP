# 12 lambda 深入与 std::function

## lambda 的组成

```cpp
[捕获列表](参数列表) -> 返回类型 { 函数体 }
```

- `[]` 不捕获；`[x]` 值捕获；`[&x]` 引用捕获；`[=]`/`[&]` 默认捕获。
- 值捕获的 `x` 默认只读，要修改需加 `mutable`。
- 泛型 lambdas（C++14）：`[](auto x) { return x + x; }`。
- 非捕获 lambda 可隐式转函数指针；捕获后不行。

## std::function

`std::function<int(int)>` 是类型擦除的可调用对象包装器，能存函数指针、lambda、仿函数、bind 结果。代价是可能有间接调用开销和堆分配；性能敏感处优先用模板。

```cpp
std::function<int(int)> make_adder(int n) {
  return [n](int x) { return x + n; };  // 值捕获 n
}
```

## 练习任务（exercise.cpp）

补全：

- `make_adder(int n)`：返回一个把输入加 n 的 lambda。
- `apply_fn(int x, const std::function<int(int)>& fn)`：调用 fn。
- `fold(v, init, op)`：用 `op` 折叠（累加/累乘都行）。
- `filter(v, pred)`：保留满足条件的元素。

## 验收

```bash
./build/stage2_stl/lesson12_lambda_function/s2_12_lambda_exercise
```
