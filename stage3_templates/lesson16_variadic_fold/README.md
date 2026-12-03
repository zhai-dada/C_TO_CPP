# 16 变长模板、fold 表达式、CTAD、std::apply

## 变长参数包

```cpp
template <typename... Ts>
auto sum(Ts... xs) { return (xs + ...); }       // 一元右折：(x1 + (x2 + x3))
```

- `sizeof...(Ts)` 在编译期给出参数个数。
- `std::forward<Args>(args)...` 保留左值/右值类别（完美转发）。
- C++17 fold：`(pack op ...)`、`(... op pack)`、`(pack op ... op init)`。

## CTAD（类模板参数推导）

```cpp
std::pair p{1, 2.5};        // 推导为 std::pair<int,double>
std::vector v{1, 2, 3};     // 推导为 std::vector<int>
```

## std::apply

把 tuple 展开成函数参数：

```cpp
std::apply([](int a, int b, int c) { return a + b + c; }, std::make_tuple(1,2,3));
```

## 练习任务（exercise.cpp）

补全：

- `sum_all(Ts...)`：fold 求和。
- `count_args(Ts...)`：返回 `sizeof...(Ts)`。
- `make_unique_emu<T>(Args&&...)`：完美转发构造 T，返回 `unique_ptr<T>`。
- `apply_sum(tuple)`：用 `std::apply` 求三个 int 之和。
- main 里用 CTAD 创建 `std::pair` 并验证类型。

## 验收

```bash
./build/stage3_templates/lesson16_variadic_fold/s3_16_variadic_exercise
```
