# 10 容器：vector / array / string / map

## C 的数组 vs C++ 容器

```c
int *a = malloc(n * sizeof(int));   // 长度要自己记，扩容要 realloc
free(a);
```

C++ 容器自己管内存、自己记大小，且移动语义让返回容器很便宜：

| 容器 | 特点 | 适用场景 |
|---|---|---|
| `std::vector<T>` | 连续内存，动态扩容 | 默认首选 |
| `std::array<T,N>` | 栈上定长数组，大小是类型一部分 | 嵌入式固定缓冲 |
| `std::string` | 可变长字符序列 | 替代 `char*` |
| `std::map<K,V>` | 有序，红黑树，O(log n) | 需要顺序遍历 |
| `std::unordered_map<K,V>` | 哈希，平均 O(1) | 不需要顺序 |

```cpp
std::vector<int> v{1, 2, 3};
v.push_back(4);
std::map<std::string, int> m{{"a", 1}, {"b", 2}};
```

## 练习任务（exercise.cpp）

补全：

- `make_evens(int n)`：返回 `{2, 4, ..., 2n}`。
- `sum_map(const std::map<std::string,int>&)`：value 求和。
- `count_key(const std::unordered_map<std::string,int>&, const std::string&)`：键存在返回 1 否则 0。
- `fill_array(int v)`：返回全为 v 的 `std::array<int,3>`。
- `concat(const std::vector<std::string>&)`：拼接字符串。

## 验收

```bash
./build/stage2_stl/lesson10_containers/s2_10_container_exercise
```
