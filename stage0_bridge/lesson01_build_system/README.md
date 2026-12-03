# 01 编译模型：从 .c 到 .cpp

## C 工程师需要改变的第一点

C 里 `int add(int,int);` 编译后符号名基本就是 `add`；C++ 会做 **name mangling**，把参数类型编进符号名，于是同名函数可以重载。代价是：C++ 目标文件不能直接和 C 目标文件按名字链接，除非用 `extern "C"`。

编译依然是四步，只是工具换成 `g++`：

```
main.cpp --预处理--> main.ii --编译--> main.s --汇编--> main.o --链接--> a.out
```

CMake 只是替你管理这条链：它生成 Makefile/Ninja，再调用编译器。`cmake -S . -B build && cmake --build build` 即可。

## 三个关键点

1. **编译单元**：`.cpp` 是 C++ 编译单元，自动定义宏 `__cplusplus`；`.c` 由 C 编译器处理，没有这个宏。
2. **`extern "C"`**：声明用 C 链接方式，常用于调用 C 库。
3. **头文件保护**：`#pragma once` 或 include guard，防止重复定义。

```cpp
#ifdef __cplusplus
extern "C" {
#endif
int c_add(int a, int b);   // 既能被 C 也能被 C++ 调用
#ifdef __cplusplus
}
#endif
```

## 练习任务（exercise.cpp）

补全三个函数：

- `c_add`：用 C 链接实现的整数加法。
- `cpp_add(int,int)` 与 `cpp_add(double,double)`：两个重载，验证 C++ 允许同名不同类型参数。
- `compiler_name`：返回字符串 `"C++17"`。

## 验收

```bash
./build/stage0_bridge/lesson01_build_system/s0_01_build_exercise
```

最后一行应为 `[ PASS ] N/N 项检查通过`。对照 `solution.cpp` 复盘。
