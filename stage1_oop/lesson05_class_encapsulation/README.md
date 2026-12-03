# 05 类与封装：struct → class

## 从 C 结构体到 C++ 类

```c
typedef struct { int value; } Counter;
void counter_inc(Counter* c);
int counter_get(const Counter* c);
```

C 里数据和操作分离，任何函数都能改 `value`。C++ 把它们绑在一起，并用访问控制表达约束：

```cpp
class Counter {
 public:
  explicit Counter(int start = 0) : value_(start) {}
  void increment() { ++value_; }
  int value() const { return value_; }
 private:
  int value_;  // 外部不可直接访问
};
```

- `class` 默认 private，`struct` 默认 public；其余完全等价。
- 构造函数用**成员初始化列表**初始化成员，比在函数体里赋值更贴近"构造"语义。
- 析构函数在对象离开作用域时自动调用，这是 RAII 的基础。
- `explicit` 阻止隐式单参数转换。

## 练习任务（exercise.cpp）

补全两个类：

- `Counter`：`explicit Counter(int start = 0)`、`increment()`、`value() const`。
- `Buffer`：构造时 `new int[n]`，析构时 `delete[]`；禁止拷贝；`size()` 与 `at(i)`（越界抛 `std::out_of_range`）。

## 验收

```bash
./build/stage1_oop/lesson05_class_encapsulation/s1_05_class_exercise
```
