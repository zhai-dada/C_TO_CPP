#include <sstream>
#include <string>
#include <vector>

#include "capstone/capstone.h"
#include "lesson_check.h"

// TODO 1：两个整数相加，返回十进制字符串
std::string add_tool(const std::vector<std::string>& args) {
  (void)args;
  return "0";
}

// TODO 2：四个浮点经 Mlp 前向，返回 "p0=..., p1=..."
std::string mlp_tool(const std::vector<std::string>& args) {
  (void)args;
  return "?";
}

// TODO 3：注册 add 与 mlp_forward
capstone::ToolRegistry make_registry() { return {}; }

// TODO 4：MockLlm + registry 构造 Agent 并 run
std::string run_agent(const std::string& question) {
  (void)question;
  return "";
}

int main() {
  auto registry = make_registry();
  CHECK(registry.has("add"));
  CHECK(registry.has("mlp_forward"));

  std::vector<std::string> two{"3", "4"};
  CHECK_EQ(registry.invoke("add", two), std::string("7"));

  std::string answer1 = run_agent("请计算 3 加 4");
  CHECK(answer1.find("7") != std::string::npos);

  std::string answer2 = run_agent("请用模型推理");
  CHECK(answer2.find("p0=") != std::string::npos);

  CHECK_REPORT();
}
