# 17 type_traits、if constexpr、detection idiom

## 编译期分支

C++17 之前要按类型走不同逻辑，得写多份模板特化或 SFINAE。现在可以直接：

```cpp
template <typename T>
auto abs_value(T v) {
  if constexpr (std::is_signed_v<T>) {
    return v < 0 ? -v : v;
  } else {
    return v;
  }
}
```

`if constexpr` 的条件在编译期求值，不满足的分支**不参与实例化**，所以不会因类型不支持某操作而报错。

## detection idiom

检测某个类型是否有 `.size()` 成员，不依赖概念（C++20）：

```cpp
template <typename T, typename = void>
struct has_size : std::false_type {};

template <typename T>
struct has_size<T, std::void_t<decltype(std::declval<T>().size())>>
    : std::true_type {};
```

## 练习任务（exercise.cpp）

补全：

- `kind_of<T>()`：`integral` / `float` / `other`。
- `abs_value(T)`：有符号取绝对值，无符号直接返回。
- `has_size` trait 的 `void_t` 特化（已给骨架，补全 `std::true_type` 分支）。

## 验收

```bash
./build/stage3_templates/lesson17_type_traits/s3_17_traits_exercise
```
