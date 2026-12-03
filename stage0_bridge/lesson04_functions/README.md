# 04 函数：重载、默认参数、inline、lambda 初探

## C 与 C++ 的函数差异

| 特性 | C | C++ |
|---|---|---|
| 同名函数不同参数 | 不允许 | 重载，编译期按参数选 |
| 默认参数 | 不支持 | `int f(int x, int scale = 2)` |
| `inline` | 建议内联，可在多个 .c 定义同名 static inline | 语义更宽松，可用于头文件 |
| 匿名函数 | 无 | lambda：`[](int x){ return x*x; }` |

注意：默认参数在**声明**处写，定义处不要再写；重载不能只靠返回类型不同。

## lambda 最小形态

```cpp
auto square = [](int x) { return x * x; };
square(5);  // 25
```

非捕获 lambda 可以隐式转成函数指针：

```cpp
int apply(int x, int (*fn)(int)) { return fn(x); }
apply(5, [](int v) { return v * v; });
```

## 练习任务（exercise.cpp）

补全：

- `area(int w, int h)` 返回矩形面积；`area(double r)` 返回圆面积（`πr²`，π 用 `3.14159265358979323846`）。
- `power(int base, int exp = 2)`：默认参数在声明处给出。
- `inline int twice(int x)`。
- `apply(int x, int (*fn)(int))`：调用传入的函数指针。

## 验收

```bash
./build/stage0_bridge/lesson04_functions/s0_04_func_exercise
```
