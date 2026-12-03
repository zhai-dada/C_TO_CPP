#include <numeric>
#include <vector>

#include "capstone/capstone.h"
#include "lesson_check.h"

// TODO 1：矩阵乘法
capstone::Tensor matmul_exercise(const capstone::Tensor& a,
                                 const capstone::Tensor& b) {
  return capstone::Tensor(a.rows, b.cols);
}

// TODO 2：ReLU
capstone::Tensor relu_exercise(const capstone::Tensor& x) {
  return x;
}

// TODO 3：softmax
std::vector<float> softmax_exercise(const std::vector<float>& x) {
  return std::vector<float>(x.size(), 0.0f);
}

// TODO 4：构造 Mlp 并前向
std::vector<float> mlp_forward(const std::vector<float>& input) {
  (void)input;
  return std::vector<float>(2, 0.0f);
}

int main() {
  capstone::Tensor a(1, 2), b(2, 1);
  a.at(0, 0) = 2.0f; a.at(0, 1) = 3.0f;
  b.at(0, 0) = 4.0f; b.at(1, 0) = 5.0f;
  const auto c = matmul_exercise(a, b);
  CHECK_EQ(c.rows, 1u);
  CHECK_EQ(c.cols, 1u);
  CHECK_NEAR(c.at(0, 0), 23.0f, 1e-5);

  capstone::Tensor r(1, 2);
  r.at(0, 0) = -1.0f; r.at(0, 1) = 2.0f;
  const auto rr = relu_exercise(r);
  CHECK_NEAR(rr.at(0, 0), 0.0f, 1e-6);
  CHECK_NEAR(rr.at(0, 1), 2.0f, 1e-6);

  std::vector<float> ones{1.0f, 1.0f};
  const auto p = softmax_exercise(ones);
  CHECK_EQ(p.size(), 2u);
  CHECK_NEAR(p[0], 0.5f, 1e-5);
  CHECK_NEAR(p[1], 0.5f, 1e-5);

  std::vector<float> input{1.0f, 2.0f, 3.0f, 4.0f};
  const auto y = mlp_forward(input);
  CHECK_EQ(y.size(), 2u);
  CHECK_NEAR(std::accumulate(y.begin(), y.end(), 0.0f), 1.0f, 1e-5);
  CHECK(y[0] >= 0.0f && y[1] >= 0.0f);

  CHECK_REPORT();
}
