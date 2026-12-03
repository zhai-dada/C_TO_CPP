# 26 Agent 循环：工具注册与 ReAct

## Agent = 模型 + 工具 + 循环

真实的 Agent 不直接回答所有问题，而是：

1. 模型看到问题，输出 `TOOL: 工具名 参数...`；
2. 框架调用工具，把结果回灌给模型；
3. 模型输出 `FINAL: 答案` 时结束。

这就是极简 ReAct（Reason + Act）。用纯文本协议而不引 JSON/网络，便于离线测试。

```cpp
class LlmBackend {
 public:
  virtual std::string complete(const std::string& prompt) = 0;
};
class ToolRegistry {
 public:
  void add(const std::string& name, ToolFn fn);
  std::string invoke(const std::string& name,
                     const std::vector<std::string>& args) const;
};
class Agent {
 public:
  std::string run(const std::string& question, int max_steps = 4);
};
```

`MockLlm` 是脚本化的假模型：按关键字输出工具调用或最终答案，让循环可离线验证。换成真实 LLM 后端时只需实现 `LlmBackend::complete`。

## 练习任务（exercise.cpp）

补全：

- `add_tool`：解析两个整数参数，返回其和的十进制字符串。
- `mlp_tool`：解析 4 个浮点，调用 `capstone::Mlp`，返回 `p0=..., p1=...`。
- `make_registry`：注册 `add` 与 `mlp_forward`。
- `run_agent`：用 `MockLlm` + registry 构造 `Agent` 并 run。

## 验收

```bash
./build/stage6_agent/lesson26_agent_loop/s6_26_agent_exercise
```
