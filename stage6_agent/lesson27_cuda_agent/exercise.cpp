#include <sstream>
#include <string>
#include <vector>

#include "capstone/capstone.h"
#include "lesson_check.h"

#ifdef USE_CUDA
extern "C" int cuda_mlp_forward(const float* input, int n, float* out);
#endif

// TODO 1：USE_CUDA 时调 cuda_mlp_forward，否则回退 capstone::Mlp
std::vector<float> mlp_backend_forward(const std::vector<float>& input) {
  (void)input;
  return std::vector<float>(2, 0.0f);
}

// TODO 2：解析四个浮点，返回 "p0=..., p1=..."
std::string tool_mlp_gpu(const std::vector<std::string>& args) {
  (void)args;
  return "?";
}

// TODO 3：注册 mlp_forward
capstone::ToolRegistry make_gpu_registry() { return {}; }

// TODO 4：MockLlm + GPU registry 构造 Agent 并 run
std::string run_gpu_agent(const std::string& question) {
  (void)question;
  return "";
}

int main() {
  std::vector<float> input{1.0f, 2.0f, 3.0f, 4.0f};
  const auto backend = mlp_backend_forward(input);
  const auto cpu = capstone::Mlp{}.forward(input);
  CHECK_EQ(backend.size(), 2u);
  CHECK_NEAR(backend[0], cpu[0], 1e-4);
  CHECK_NEAR(backend[1], cpu[1], 1e-4);

  auto registry = make_gpu_registry();
  CHECK(registry.has("mlp_forward"));
  std::vector<std::string> args{"1", "2", "3", "4"};
  CHECK(registry.invoke("mlp_forward", args).find("p0=") != std::string::npos);

  std::string answer = run_gpu_agent("请用模型推理");
  CHECK(answer.find("p0=") != std::string::npos);

  CHECK_REPORT();
}
