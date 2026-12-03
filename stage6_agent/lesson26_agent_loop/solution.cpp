#include <sstream>
#include <string>
#include <vector>

#include "capstone/capstone.h"
#include "lesson_check.h"

std::string add_tool(const std::vector<std::string>& args) {
  if (args.size() < 2) return "错误: add 需要两个整数";
  return std::to_string(std::stoi(args[0]) + std::stoi(args[1]));
}

std::string mlp_tool(const std::vector<std::string>& args) {
  if (args.size() < 4) return "错误: mlp_forward 需要四个数";
  std::vector<float> input;
  for (std::size_t i = 0; i < 4; ++i) input.push_back(std::stof(args[i]));
  capstone::Mlp mlp;
  const auto p = mlp.forward(input);
  std::ostringstream os;
  os << "p0=" << p[0] << ", p1=" << p[1];
  return os.str();
}

capstone::ToolRegistry make_registry() {
  capstone::ToolRegistry registry;
  registry.add("add", add_tool);
  registry.add("mlp_forward", mlp_tool);
  return registry;
}

std::string run_agent(const std::string& question) {
  auto registry = make_registry();
  capstone::MockLlm llm;
  capstone::Agent agent(llm, registry);
  return agent.run(question);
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
