# 11 迭代器与算法：少写循环

## C 的写法

```c
for (int i = 0; i < n; ++i) if (a[i] > 0) count++;
qsort(a, n, sizeof(int), cmp_int);
```

C++ 把"遍历"和"做什么"分开：迭代器描述范围，算法描述动作。

```cpp
int count = std::count_if(v.begin(), v.end(), [](int x) { return x > 0; });
std::sort(v.begin(), v.end(), std::greater<int>{});
int sum = std::accumulate(v.begin(), v.end(), 0);
```

常用算法：`find` / `find_if` / `count_if` / `sort` / `transform` / `accumulate` / `copy_if`。

**注意**：`std::accumulate` 在 `<numeric>`，`sort/find/transform` 在 `<algorithm>`。

## 练习任务（exercise.cpp）

补全：

- `count_positive`：统计正数个数（`count_if`）。
- `sort_desc`：原地降序（`sort` + `greater`）。
- `product_all`：累乘（`accumulate` + `std::multiplies<int>`）。
- `squared`：每个元素平方（`transform`）。
- `contains`：`find` 判断是否存在。

## 验收

```bash
./build/stage2_stl/lesson11_algorithms/s2_11_algo_exercise
```
