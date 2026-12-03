#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "capstone/capstone.h"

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

int main() {
  capstone::ToolRegistry registry;
  registry.add("add", add_tool);
  registry.add("mlp_forward", mlp_tool);

  capstone::MockLlm llm;
  capstone::Agent agent(llm, registry);

  std::cout << agent.run("请计算 3 加 4") << '\n';
  std::cout << agent.run("请用模型推理") << '\n';
  return 0;
}
