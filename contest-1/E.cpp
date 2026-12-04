#include <iostream>
#include <vector>

long long Max(long long first, long long second) {
  if (first > second) {
    return first;
  }
  return second;
}

int FindBestIndex(const std::vector<long long>& first_sequence,
                  const std::vector<long long>& second_sequence,
                  long long shift) {
  int sequence_size = static_cast<int>(first_sequence.size());

  int left = 0;
  int right = sequence_size;

  while (left < right) {
    int middle = left + (right - left) / 2;

    if (first_sequence[middle] + shift >= second_sequence[middle]) {
      right = middle;
    } else {
      left = middle + 1;
    }
  }

  if (left == 0) {
    return 0;
  }

  if (left == sequence_size) {
    return sequence_size - 1;
  }

  long long current_value =
      Max(first_sequence[left] + shift, second_sequence[left]);

  long long previous_value =
      Max(first_sequence[left - 1] + shift, second_sequence[left - 1]);
  if (previous_value <= current_value) {
    return left - 1;
  }

  return left;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int sequence_size;
  std::cin >> sequence_size;

  std::vector<long long> first_sequence(sequence_size);
  std::vector<long long> second_sequence(sequence_size);

  for (int index = 0; index < sequence_size; ++index) {
    std::cin >> first_sequence[index];
  }

  for (int index = 0; index < sequence_size; ++index) {
    std::cin >> second_sequence[index];
  }

  int query_count;
  std::cin >> query_count;

  for (int query = 0; query < query_count; ++query) {
    long long shift;
    std::cin >> shift;

    int answer = FindBestIndex(first_sequence, second_sequence, shift);

    std::cout << answer + 1 << '\n';
  }

  return 0;
}
