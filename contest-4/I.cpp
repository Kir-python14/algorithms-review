#include <iostream>
#include <vector>

constexpr unsigned long long c_initial_seed = 42;
constexpr int c_first_shift = 13;
constexpr int c_second_shift = 7;
constexpr int c_third_shift = 17;

struct Node {
  long long score = 0;
  long long coins = 0;
  long long pending = 0;
  unsigned long long priority = 0;
  int left = 0;
  int right = 0;
  int size = 0;
};

struct Parts {
  int left;
  int right;
};

class Rating {
 public:
  explicit Rating(int player_count) : nodes_(player_count + 1) {
    unsigned long long seed = c_initial_seed;
    for (int player = 1; player <= player_count; ++player) {
      seed ^= seed << c_first_shift;
      seed ^= seed >> c_second_shift;
      seed ^= seed << c_third_shift;
      nodes_[player].priority = seed;
      nodes_[player].size = 1;
      Insert(player);
    }
  }

  void PlayRound(int player, long long points) {
    if (points == 0) {
      return;
    }

    long long old_score = nodes_[player].score;
    long long new_score = old_score + points;
    root_ = Erase(root_, player);

    int rank_change = CountGreater(new_score) - CountGreater(old_score);
    nodes_[player].coins += rank_change < 0 ? -rank_change : rank_change;

    long long low = old_score < new_score ? old_score : new_score;
    long long high = old_score < new_score ? new_score : old_score;
    AddBelow(high, 1);
    AddBelow(low, -1);

    nodes_[player].score = new_score;
    Insert(player);
  }

  void PrintCoins() {
    PushAll(root_);
    int size = static_cast<int>(nodes_.size());
    for (int player = 1; player < size; ++player) {
      if (player > 1) {
        std::cout << ' ';
      }
      std::cout << nodes_[player].coins;
    }
    std::cout << '\n';
  }

 private:
  bool Less(int first, int second) const {
    if (nodes_[first].score != nodes_[second].score) {
      return nodes_[first].score < nodes_[second].score;
    }
    return first < second;
  }

  void AddCoins(int vertex, long long delta) {
    if (vertex != 0) {
      nodes_[vertex].coins += delta;
      nodes_[vertex].pending += delta;
    }
  }

  void Push(int vertex) {
    Node& node = nodes_[vertex];
    if (node.pending != 0) {
      AddCoins(node.left, node.pending);
      AddCoins(node.right, node.pending);
      node.pending = 0;
    }
  }

  void Pull(int vertex) {
    Node& node = nodes_[vertex];
    node.size = nodes_[node.left].size + 1 + nodes_[node.right].size;
  }

  Parts Split(int vertex, int player) {
    if (vertex == 0) {
      return {0, 0};
    }
    Push(vertex);
    if (Less(vertex, player)) {
      Parts parts = Split(nodes_[vertex].right, player);
      nodes_[vertex].right = parts.left;
      Pull(vertex);
      return {vertex, parts.right};
    }
    Parts parts = Split(nodes_[vertex].left, player);
    nodes_[vertex].left = parts.right;
    Pull(vertex);
    return {parts.left, vertex};
  }

  int Merge(int left, int right) {
    if (left == 0) {
      return right;
    }
    if (right == 0) {
      return left;
    }
    if (nodes_[left].priority > nodes_[right].priority) {
      Push(left);
      nodes_[left].right = Merge(nodes_[left].right, right);
      Pull(left);
      return left;
    }
    Push(right);
    nodes_[right].left = Merge(left, nodes_[right].left);
    Pull(right);
    return right;
  }

  void Insert(int player) {
    Parts parts = Split(root_, player);
    root_ = Merge(Merge(parts.left, player), parts.right);
  }

  int Erase(int vertex, int player) {
    Push(vertex);
    Node& node = nodes_[vertex];
    if (vertex == player) {
      int merged = Merge(node.left, node.right);
      node.left = 0;
      node.right = 0;
      node.size = 1;
      return merged;
    }
    if (Less(player, vertex)) {
      node.left = Erase(node.left, player);
    } else {
      node.right = Erase(node.right, player);
    }
    Pull(vertex);
    return vertex;
  }

  int CountGreater(long long score) const {
    int count = 0;
    int vertex = root_;
    while (vertex != 0) {
      const Node& node = nodes_[vertex];
      if (node.score > score) {
        count += 1 + nodes_[node.right].size;
        vertex = node.left;
      } else {
        vertex = node.right;
      }
    }
    return count;
  }

  void AddBelow(long long bound, long long delta) {
    int vertex = root_;
    while (vertex != 0) {
      Push(vertex);
      Node& node = nodes_[vertex];
      if (node.score < bound) {
        node.coins += delta;
        AddCoins(node.left, delta);
        vertex = node.right;
      } else {
        vertex = node.left;
      }
    }
  }

  void PushAll(int vertex) {
    if (vertex == 0) {
      return;
    }
    Push(vertex);
    PushAll(nodes_[vertex].left);
    PushAll(nodes_[vertex].right);
  }

  std::vector<Node> nodes_;
  int root_ = 0;
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int player_count;
  int round_count;
  std::cin >> player_count >> round_count;
  Rating rating(player_count);
  for (int round = 0; round < round_count; ++round) {
    int player;
    long long points;
    std::cin >> player >> points;
    rating.PlayRound(player, points);
  }
  rating.PrintCoins();
  return 0;
}
