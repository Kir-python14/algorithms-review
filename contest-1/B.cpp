#include <cmath>
#include <iostream>
#include <vector>

constexpr int c_precision = 10;

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int array_size;
  std::cin >> array_size;

  std::vector<double> prefix_log(array_size + 1);

  for (int index = 0; index < array_size; ++index) {
    double value;
    std::cin >> value;
    prefix_log[index + 1] = prefix_log[index] + std::log(value);
  }

  int query_count;
  std::cin >> query_count;

  std::cout << std::fixed;
  std::cout.precision(c_precision);

  for (int query = 0; query < query_count; ++query) {
    int left;
    std::cin >> left;

    int right;
    std::cin >> right;

    int length = right - left + 1;
    double log_sum = prefix_log[right + 1] - prefix_log[left];
    double answer = std::exp(log_sum / length);

    std::cout << answer << '\n';
  }
}
