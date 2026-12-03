# 20 future / async、内存序、shared_mutex

## async / future

```cpp
auto f = std::async(std::launch::async, [](int a, int b) { return a + b; }, 1, 2);
int result = f.get();   // 阻塞等待结果；异常也会在这里重新抛出
```

比手工 `thread + 共享变量 + join` 更直接：结果通过 future 传回。

## 内存序

`std::atomic` 的 `memory_order_relaxed` 只保证原子性；`acquire/release` 建立跨线程同步关系；`seq_cst`（默认）提供全局顺序。多数场景用默认值即可，性能敏感且逻辑简单时才用 relaxed。

## shared_mutex（C++17）

读写锁：多个读者可并发，写者独占。

```cpp
std::shared_mutex m;
{
  std::shared_lock lock(m);      // 共享读
  use(value);
}
{
  std::unique_lock lock(m);      // 独占写
  value = 9;
}
```

## 练习任务（exercise.cpp）

补全：

- `async_add(a,b)`：用 `std::async` 返回 a+b。
- `parallel_sum_async(n,chunks)`：多个 future 并行求和。
- `relaxed_counter()`：两次 relaxed fetch_add 后 acquire load。
- `shared_read_value` / `exclusive_write`：读写锁。

## 验收

```bash
./build/stage4_concurrency/lesson20_future_memory/s4_20_future_exercise
```
