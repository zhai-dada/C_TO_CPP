#pragma once

// Capstone 公共头文件（header-only）：小 MLP 推理 + ReAct Agent 骨架。
// 课程 25 学 Tensor/前向，课程 26 学工具调用循环，课程 27 接 CUDA backend。

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <sstream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace capstone {

// ---------- 1. 张量与前向计算（CPU） ----------

struct Tensor {
  std::size_t rows = 0;
  std::size_t cols = 0;
  std::vector<float> data;

  Tensor() = default;
  Tensor(std::size_t r, std::size_t c) : rows(r), cols(c), data(r * c, 0.0f) {}

  float& at(std::size_t r, std::size_t c) { return data[r * cols + c]; }
  float at(std::size_t r, std::size_t c) const { return data[r * cols + c]; }
};

inline Tensor matmul(const Tensor& a, const Tensor& b) {
  if (a.cols != b.rows) throw std::invalid_argument("矩阵维度不匹配");
  Tensor out(a.rows, b.cols);
  for (std::size_t i = 0; i < a.rows; ++i) {
    for (std::size_t k = 0; k < a.cols; ++k) {
      const float av = a.at(i, k);
      for (std::size_t j = 0; j < b.cols; ++j) {
        out.at(i, j) += av * b.at(k, j);
      }
    }
  }
  return out;
}

inline Tensor relu(const Tensor& x) {
  Tensor out = x;
  for (float& v : out.data) v = (v > 0.0f) ? v : 0.0f;
  return out;
}

inline std::vector<float> softmax(const std::vector<float>& x) {
  if (x.empty()) return {};
  const float max_v = *std::max_element(x.begin(), x.end());
  std::vector<float> out;
  out.reserve(x.size());
  float sum = 0.0f;
  for (float v : x) {
    const float e = std::exp(v - max_v);
    out.push_back(e);
    sum += e;
  }
  for (float& v : out) v /= sum;
  return out;
}

inline Tensor random_weights(std::size_t r, std::size_t c, unsigned seed) {
  Tensor t(r, c);
  std::mt19937 gen(seed);
  std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
  for (float& v : t.data) v = dist(gen);
  return t;
}

// 固定权重的 4 -> 8 -> 2 小 MLP，可复现
class Mlp {
 public:
  Mlp()
      : w1_(random_weights(4, 8, 42)),
        w2_(random_weights(8, 2, 7)),
        b1_(8, 0.1f),
        b2_(2, -0.1f) {}

  std::vector<float> forward(const std::vector<float>& input) const {
    if (input.size() != 4) throw std::invalid_argument("MLP 需要 4 个输入");
    Tensor x(1, 4);
    std::copy(input.begin(), input.end(), x.data.begin());

    Tensor h = matmul(x, w1_);
    for (std::size_t j = 0; j < h.cols; ++j) h.at(0, j) += b1_[j];
    h = relu(h);

    Tensor o = matmul(h, w2_);
    for (std::size_t j = 0; j < o.cols; ++j) o.at(0, j) += b2_[j];
    return softmax({o.at(0, 0), o.at(0, 1)});
  }

 private:
  Tensor w1_, w2_;
  std::vector<float> b1_, b2_;
};

// ---------- 2. 模型后端与脚本化 Mock LLM ----------

class LlmBackend {
 public:
  virtual ~LlmBackend() = default;
  virtual std::string complete(const std::string& prompt) = 0;
};

inline std::vector<std::string> split_ws(const std::string& s) {
  std::istringstream iss(s);
  std::vector<std::string> out;
  std::string token;
  while (iss >> token) out.push_back(token);
  return out;
}

inline std::string trim(std::string s) {
  const char* ws = " \t\n\r";
  const auto begin = s.find_first_not_of(ws);
  if (begin == std::string::npos) return "";
  const auto end = s.find_last_not_of(ws);
  return s.substr(begin, end - begin + 1);
}

// 离线、确定性的假模型：按关键字输出 TOOL:/FINAL:，便于测试 Agent 循环
class MockLlm : public LlmBackend {
 public:
  std::string complete(const std::string& prompt) override {
    const std::string marker = "工具结果:";
    const auto pos = prompt.rfind(marker);
    if (pos != std::string::npos) {
      return "FINAL: 已完成，结果是 " + trim(prompt.substr(pos + marker.size()));
    }
    if (prompt.find("模型") != std::string::npos ||
        prompt.find("推理") != std::string::npos ||
        prompt.find("mlp") != std::string::npos) {
      return "TOOL: mlp_forward 1 2 3 4";
    }
    if (prompt.find("计算") != std::string::npos ||
        prompt.find("加") != std::string::npos) {
      return "TOOL: add 3 4";
    }
    return "FINAL: 我可以帮你做加法或模型推理。";
  }
};

// ---------- 3. 工具注册与 ReAct 循环 ----------

using ToolFn = std::function<std::string(const std::vector<std::string>&)>;

class ToolRegistry {
 public:
  void add(const std::string& name, ToolFn fn) { tools_[name] = std::move(fn); }

  bool has(const std::string& name) const { return tools_.count(name) != 0; }

  std::string invoke(const std::string& name,
                     const std::vector<std::string>& args) const {
    const auto it = tools_.find(name);
    if (it == tools_.end()) return "错误: 未注册工具 " + name;
    return it->second(args);
  }

  std::vector<std::string> names() const {
    std::vector<std::string> out;
    for (const auto& kv : tools_) out.push_back(kv.first);
    return out;
  }

 private:
  std::unordered_map<std::string, ToolFn> tools_;
};

class Agent {
 public:
  Agent(LlmBackend& llm, ToolRegistry& tools) : llm_(llm), tools_(tools) {}

  // 极简 ReAct：模型输出 TOOL: name args 就调用工具并回灌结果，
  // 输出 FINAL: text 就结束；文本协议避免引入 JSON/网络依赖。
  std::string run(const std::string& question, int max_steps = 4) {
    std::string context = question;
    for (int step = 0; step < max_steps; ++step) {
      const std::string reply = llm_.complete(context);
      const std::vector<std::string> tokens = split_ws(reply);
      if (tokens.empty()) return "错误: 模型返回空内容";

      if (tokens[0] == "TOOL:" && tokens.size() >= 2) {
        const std::vector<std::string> args(tokens.begin() + 2, tokens.end());
        const std::string result = tools_.invoke(tokens[1], args);
        context = question + "\n工具结果: " + result;
        continue;
      }
      if (tokens[0] == "FINAL:") {
        const auto pos = reply.find("FINAL:");
        return trim(reply.substr(pos + 6));
      }
      return "错误: 无法解析回复 " + reply;
    }
    return "错误: 超过最大步数";
  }

 private:
  LlmBackend& llm_;
  ToolRegistry& tools_;
};

}  // namespace capstone
