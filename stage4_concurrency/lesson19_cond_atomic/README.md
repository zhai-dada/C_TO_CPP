# 19 condition_variable 与 atomic

## 条件变量

mutex 解决"互斥"，条件变量解决"等待某个条件成立"：

```cpp
std::condition_variable cv;
std::unique_lock<std::mutex> lk(m);
cv.wait(lk, [&] { return !queue.empty() || done; });  // 原子地释放锁并等待
```

用 predicate 形式的 `wait` 可避免虚假唤醒问题。

## atomic

`std::atomic<int>` 提供免锁的原子读写，`fetch_add` 等价于 C11 的 `atomic_fetch_add`。本课的计数器用 `memory_order_relaxed`：只要求原子性，不要求跨线程顺序（顺序由 join 保证）。

## 练习任务（exercise.cpp）

补全：

- `atomic_increment_many(counter, times, nthreads)`：n 个线程各加 times 次。
- `produce_consume(n)`：生产者线程把 1..n 放入队列并 notify，主线程用条件变量取出求和。

## 验收

```bash
./build/stage4_concurrency/lesson19_cond_atomic/s4_19_cond_exercise
```
