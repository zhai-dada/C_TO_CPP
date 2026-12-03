# 09 运算符重载与特殊成员函数

## 让自定义类型像内建类型一样用

C 里要写 `vec_add(&a, &b, &out)`；C++ 可以写 `c = a + b`。运算符本质是函数：

```cpp
Vec2 operator+(const Vec2& rhs) const;   // 成员函数，this 是左操作数
Vec2& operator+=(const Vec2& rhs);       // 复合赋值优先实现，+ 复用它
double operator[](int i) const;          // 下标
bool operator==(const Vec2& rhs) const;
friend std::ostream& operator<<(std::ostream&, const Vec2&);
explicit operator double() const;        // 转 double（这里表示长度）
```

## 规则与陷阱

- 不能发明新运算符，也不能改变优先级/结合性/操作数个数。
- `operator[]` 通常返回引用以便赋值；const 版本返回 const 引用。
- `+` 用 `+=` 实现：`Vec2 operator+(Vec2 lhs, const Vec2& rhs) { return lhs += rhs; }`，避免重复代码。
- 转换运算符建议 `explicit`，防止意外隐式转换。
- 输出运算符要做成 `friend` 非成员，才能 `std::cout << v`。

## 练习任务（exercise.cpp）

补全 `Vec2` 的 `operator+=`、`operator+`、`operator[]`、`operator==`、`operator<<`、`explicit operator double`（返回长度）。

## 验收

```bash
./build/stage1_oop/lesson09_operators/s1_09_op_exercise
```
