#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "capstone/capstone.h"
#include "lesson_check.h"

#ifdef USE_CUDA
extern "C" int cuda_mlp_forward(const float* input, int n, float* out);
#endif

std::vector<float> mlp_backend_forward(const std::vector<float>& input) {
#ifdef USE_CUDA
  std::vector<float> out(2, 0.0f);
  if (cuda_mlp_forward(input.data(), static_cast<int>(input.size()), out.data()) != 0) {
    return {};
  }
  return out;
#else
  return capstone::Mlp{}.forward(input);
#endif
}

std::string tool_mlp_gpu(const std::vector<std::string>& args) {
  if (args.size() < 4) return "错误: 需要四个数";
  std::vector<float> input;
  for (std::size_t i = 0; i < 4; ++i) input.push_back(std::stof(args[i]));
  const auto p = mlp_backend_forward(input);
  std::ostringstream os;
  os << "p0=" << p[0] << ", p1=" << p[1];
  return os.str();
}

int main() {
  std::vector<float> input{1.0f, 2.0f, 3.0f, 4.0f};
  const auto gpu = mlp_backend_forward(input);
  const auto cpu = capstone::Mlp{}.forward(input);
#ifdef USE_CUDA
  std::cout << "[CUDA 后端] ";
#else
  std::cout << "[CPU 后端] ";
#endif
  std::cout << gpu[0] << ", " << gpu[1] << '\n';
  std::cout << "CPU 参考 = " << cpu[0] << ", " << cpu[1] << '\n';

  CHECK_EQ(gpu.size(), 2u);
  CHECK_NEAR(gpu[0], cpu[0], 1e-4);
  CHECK_NEAR(gpu[1], cpu[1], 1e-4);
  CHECK_REPORT();
}
