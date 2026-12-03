# 07 RAII 与智能指针：不用手写 free

## C 的痛点

```c
int* p = malloc(sizeof(int));
if (err) { return -1; }   /* 忘记 free，泄漏 */
free(p);
```

异常、提前 return、多条分支都会让 `free` 漏掉。C++ 用 RAII：**资源在构造函数里获取、析构函数里释放**，栈对象离开作用域就自动释放。

| 智能指针 | 语义 | 对应 C |
|---|---|---|
| `std::unique_ptr<T>` | 独占所有权，不可拷贝，可 move | 独占的 `T*` |
| `std::shared_ptr<T>` | 引用计数共享 | 手写 refcount |
| `std::weak_ptr<T>` | 观察者，不增加计数 | 不持有所有权的裸指针 |

```cpp
auto p = std::make_unique<int>(42);      // 优于 new int(42)
auto s = std::make_shared<int>(7);
std::weak_ptr<int> w = s;
if (auto locked = w.lock()) { /* 对象还活着 */ }
```

`weak_ptr` 用于打破 `shared_ptr` 的循环引用，也是缓存/观察者场景的常用工具。

## 练习任务（exercise.cpp）

补全：

- `make_int(int)` → `std::unique_ptr<int>`
- `make_shared_int(int)` → `std::shared_ptr<int>`
- `read_weak(const std::weak_ptr<int>&)`：对象活着返回其值，否则返回 -1
- `make_array(std::size_t n, int value)` → `std::unique_ptr<int[]>`（C++14 起支持）
- `sum_array(const std::unique_ptr<int[]>&, std::size_t n)`

## 验收

```bash
./build/stage1_oop/lesson07_smart_pointers/s1_07_smartptr_exercise
```
