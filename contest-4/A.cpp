#include <iostream>
#include <vector>

constexpr long long c_modulus = 1'000'000'000;

void UpdateHeight(std::vector<int>& heights, const std::vector<int>& left_child,
                  const std::vector<int>& right_child, int vertex) {
  int left_height = heights[left_child[vertex]];
  int right_height = heights[right_child[vertex]];
  heights[vertex] =
      (left_height > right_height ? left_height : right_height) + 1;
}

int BalanceFactor(const std::vector<int>& heights,
                  const std::vector<int>& left_child,
                  const std::vector<int>& right_child, int vertex) {
  return heights[right_child[vertex]] - heights[left_child[vertex]];
}

int RotateLeft(std::vector<int>& heights, std::vector<int>& left_child,
               std::vector<int>& right_child, int vertex) {
  int new_root = right_child[vertex];
  right_child[vertex] = left_child[new_root];
  left_child[new_root] = vertex;
  UpdateHeight(heights, left_child, right_child, vertex);
  UpdateHeight(heights, left_child, right_child, new_root);
  return new_root;
}

int RotateRight(std::vector<int>& heights, std::vector<int>& left_child,
                std::vector<int>& right_child, int vertex) {
  int new_root = left_child[vertex];
  left_child[vertex] = right_child[new_root];
  right_child[new_root] = vertex;
  UpdateHeight(heights, left_child, right_child, vertex);
  UpdateHeight(heights, left_child, right_child, new_root);
  return new_root;
}

int Balance(std::vector<int>& heights, std::vector<int>& left_child,
            std::vector<int>& right_child, int vertex) {
  UpdateHeight(heights, left_child, right_child, vertex);
  int factor = BalanceFactor(heights, left_child, right_child, vertex);

  if (factor == 2) {
    int child = right_child[vertex];
    if (BalanceFactor(heights, left_child, right_child, child) < 0) {
      right_child[vertex] =
          RotateRight(heights, left_child, right_child, child);
    }
    return RotateLeft(heights, left_child, right_child, vertex);
  }

  if (factor == -2) {
    int child = left_child[vertex];
    if (BalanceFactor(heights, left_child, right_child, child) > 0) {
      left_child[vertex] = RotateLeft(heights, left_child, right_child, child);
    }
    return RotateRight(heights, left_child, right_child, vertex);
  }

  return vertex;
}

int Insert(std::vector<long long>& keys, std::vector<int>& heights,
           std::vector<int>& left_child, std::vector<int>& right_child,
           int vertex, long long value) {
  if (vertex == 0) {
    int new_vertex = static_cast<int>(keys.size());
    keys.push_back(value);
    heights.push_back(1);
    left_child.push_back(0);
    right_child.push_back(0);
    return new_vertex;
  }

  if (value == keys[vertex]) {
    return vertex;
  }

  if (value < keys[vertex]) {
    left_child[vertex] = Insert(keys, heights, left_child, right_child,
                                left_child[vertex], value);
  } else {
    right_child[vertex] = Insert(keys, heights, left_child, right_child,
                                 right_child[vertex], value);
  }

  return Balance(heights, left_child, right_child, vertex);
}

long long LowerBound(const std::vector<long long>& keys,
                     const std::vector<int>& left_child,
                     const std::vector<int>& right_child, int vertex,
                     long long value) {
  long long answer = -1;
  while (vertex != 0) {
    if (keys[vertex] >= value) {
      answer = keys[vertex];
      vertex = left_child[vertex];
    } else {
      vertex = right_child[vertex];
    }
  }
  return answer;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int query_count;
  std::cin >> query_count;

  std::vector<long long> keys(1);
  std::vector<int> left_child(1);
  std::vector<int> right_child(1);
  std::vector<int> heights(1);
  keys.reserve(query_count + 1);
  left_child.reserve(query_count + 1);
  right_child.reserve(query_count + 1);
  heights.reserve(query_count + 1);

  int root = 0;
  long long last_answer = 0;
  bool previous_was_query = false;

  for (int query = 0; query < query_count; ++query) {
    char operation;
    long long value;
    std::cin >> operation >> value;

    if (operation == '+') {
      if (previous_was_query) {
        value = (value + last_answer) % c_modulus;
      }
      root = Insert(keys, heights, left_child, right_child, root, value);
      previous_was_query = false;
    } else {
      last_answer = LowerBound(keys, left_child, right_child, root, value);
      std::cout << last_answer << '\n';
      previous_was_query = true;
    }
  }

  return 0;
}
