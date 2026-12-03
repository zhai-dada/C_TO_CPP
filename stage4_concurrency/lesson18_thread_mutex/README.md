# 18 thread / mutex / lock_guard / scoped_lock

## 从 pthread 到 std::thread

```c
pthread_t tid;
pthread_create(&tid, NULL, worker, arg);
pthread_join(tid, NULL);
```

C++ 用 RAII 管理线程：

```cpp
std::thread t([] { /* 工作 */ });
t.join();   // 不 join/detach 的线程在析构时会 std::terminate
```

互斥量也用 RAII 上锁，避免忘记解锁：

```cpp
std::mutex m;
{
  std::lock_guard<std::mutex> lock(m);   // 构造上锁，析构解锁
  shared += partial;
}
```

## 多锁死锁

同时锁两个 mutex 时手写顺序容易死锁，C++17 提供 `std::scoped_lock`：

```cpp
std::scoped_lock lock(a, b);   // 用死锁避免算法一次性锁住
```

## 练习任务（exercise.cpp）

补全：

- `partial_sum(begin,end)`：求 `[begin,end)` 的整数和。
- `parallel_sum(n, nthreads)`：拆分区间，开 n 个线程并行求和，用 `lock_guard` 累加。
- `scoped_lock_two(a,b,v)`：用 `scoped_lock` 同时锁两个 mutex，然后把 v 加 1。

## 验收

```bash
./build/stage4_concurrency/lesson18_thread_mutex/s4_18_thread_exercise
```
