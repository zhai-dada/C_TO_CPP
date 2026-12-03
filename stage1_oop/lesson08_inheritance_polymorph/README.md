# 08 继承与多态：虚函数、override、final

## C 里的手写多态

```c
typedef struct { int type; } Shape;
double shape_area(const Shape* s) {
  switch (s->type) { case CIRCLE: ...; case RECT: ...; }
}
```

每加一种形状就要改所有 `switch`。C++ 用虚函数把分派交给对象本身：

```cpp
class Shape {
 public:
  virtual ~Shape() = default;        // 基类析构必须 virtual
  virtual double area() const = 0;   // 纯虚：Shape 变抽象基类
  virtual const char* name() const { return "Shape"; }
};
class Circle : public Shape {
  double area() const override;      // override 让编译器检查签名
};
```

## 三个关键字

- `virtual`：启用动态分派（vtable 查找），通过基类指针/引用调用时落到派生类实现。
- `override`：显式声明覆盖；签名写错会编译报错。
- `final`：禁止再被继承，或禁止再被覆盖。

**规则**：通过基类指针删除派生对象时，基类析构函数必须是 `virtual`，否则派生部分不被析构（ UB）。

## 练习任务（exercise.cpp）

补全 `Circle`、`Rect` 的构造、`area()`、`name()`，以及 `total_area()`（遍历多态集合求和）。

## 验收

```bash
./build/stage1_oop/lesson08_inheritance_polymorph/s1_08_poly_exercise
```
