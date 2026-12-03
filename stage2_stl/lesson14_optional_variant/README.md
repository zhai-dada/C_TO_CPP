# 14 optional / variant / any / string_view / filesystem / byte

## 替代 C 里的"魔法值"

```c
int parse(const char* s);  // 失败返回 -1？可 -1 是合法输入怎么办
```

C++17 提供了带类型的替代方案：

| 类型 | 用途 | 替代写法 |
|---|---|---|
| `std::optional<T>` | 可能有值也可能没有 | `T` + 错误码/魔法值 |
| `std::variant<T,U>` | 多种类型中的一种 | `union` + type tag |
| `std::any` | 任意类型（类型擦除） | `void*` |
| `std::string_view` | 非拥有字符串视图 | `const char*` + 长度 |
| `std::filesystem` | 路径/文件操作 | `stat`/`opendir` |
| `std::byte` | 强类型字节 | `unsigned char`（嵌入式常用） |

```cpp
std::optional<int> n = parse_int("42");
if (n) use(*n);
std::variant<int, std::string> v = 123;
if (std::holds_alternative<int>(v)) ...
```

## 练习任务（exercise.cpp）

补全：

- `parse_int`：纯数字串返回 `optional<int>`，否则 `nullopt`。
- `parse_value`：数字返回 int，否则返回原字符串（`variant`）。
- `make_any`：包装一个 int。
- `count_digits`：统计 `string_view` 中数字字符个数。
- `file_exists`：用 `std::filesystem::exists` 的 `error_code` 重载（不抛异常）。
- `set_bit`：把 `std::byte` 的第 bit 位置 1。

## 验收

```bash
./build/stage2_stl/lesson14_optional_variant/s2_14_variant_exercise
```
