# 06 移动语义与 Rule of Five

## 问题

C 里返回大数组靠手写 `memcpy` 或传输出参数。C++ 里如果类管理资源（这里是 `int*`），默认拷贝构造是**浅拷贝**，两个对象会 delete 同一块内存。

要么禁掉拷贝（上一课 Buffer 的做法），要么实现 Rule of Five：

```cpp
~DynArray();                                  // 析构
DynArray(const DynArray&);                    // 拷贝构造
DynArray& operator=(const DynArray&);         // 拷贝赋值
DynArray(DynArray&&) noexcept;                // 移动构造
DynArray& operator=(DynArray&&) noexcept;     // 移动赋值
```

## 移动 = 偷资源

```cpp
DynArray::DynArray(DynArray&& other) noexcept
    : data_(other.data_), size_(other.size_) {
  other.data_ = nullptr;   // 关键：置空，避免对方析构时释放同一块内存
  other.size_ = 0;
}
```

- 右值引用 `T&&` 绑定即将销毁的对象；`std::move` 只是强制转成右值，不移动任何东西。
- 移动操作应标 `noexcept`，否则标准容器扩容时倾向拷贝而非移动。
- 拷贝赋值的安全写法是 copy-and-swap：先复制到临时对象，再交换。

## 练习任务（exercise.cpp）

补全 `DynArray` 的五个特殊成员函数（声明已给全）。要求：

- 拷贝构造/拷贝赋值做**深拷贝**；
- 移动构造/移动赋值接管指针并把源对象置为空；
- 移动操作 `noexcept`。

## 验收

```bash
./build/stage1_oop/lesson06_move_rule_of_five/s1_06_move_exercise
```
