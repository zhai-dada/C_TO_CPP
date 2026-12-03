#include <iostream>
#include <numeric>

#include "capstone/capstone.h"

int main() {
  capstone::Tensor a(1, 2), b(2, 1);
  a.at(0, 0) = 2.0f;
  a.at(0, 1) = 3.0f;
  b.at(0, 0) = 4.0f;
  b.at(1, 0) = 5.0f;
  const auto c = capstone::matmul(a, b);
  std::cout << "[1x2] * [2x1] = " << c.at(0, 0) << '\n';

  const auto p = capstone::softmax({1.0f, 1.0f});
  std::cout << "softmax(1,1) = " << p[0] << ", " << p[1] << '\n';

  capstone::Mlp mlp;
  const auto y = mlp.forward({1.0f, 2.0f, 3.0f, 4.0f});
  std::cout << "MLP 输出 = " << y[0] << ", " << y[1] << '\n';
  std::cout << "概率和 = " << std::accumulate(y.begin(), y.end(), 0.0f) << '\n';
  return 0;
}
