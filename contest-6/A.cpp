#include <iostream>
#include <vector>

constexpr int cFirstShift = 30;
constexpr int cSecondShift = 27;
constexpr int cThirdShift = 31;
constexpr unsigned long long cFirstMultiplier = 0xbf58476d1ce4e5b9ULL;
constexpr unsigned long long cSecondMultiplier = 0x94d049bb133111ebULL;

struct Node {
  int value = 0;
  int next = 0;
};

class HashSet {
 public:
  explicit HashSet(int query_count) : nodes_(1) {
    int bucket_count = 1;
    while (bucket_count < query_count) {
      bucket_count *= 2;
    }
    heads_.resize(bucket_count);
    nodes_.reserve(query_count + 1);
  }

  void Insert(int value) {
    int bucket = BucketIndex(value);
    if (Find(heads_[bucket], value) != 0) {
      return;
    }

    int vertex = static_cast<int>(nodes_.size());
    nodes_.push_back({value, heads_[bucket]});
    heads_[bucket] = vertex;
  }

  void Erase(int value) {
    int bucket = BucketIndex(value);
    int previous = 0;
    int current = heads_[bucket];
    while (current != 0 && nodes_[current].value != value) {
      previous = current;
      current = nodes_[current].next;
    }
    if (current == 0) {
      return;
    }

    int next = nodes_[current].next;
    if (previous == 0) {
      heads_[bucket] = next;
    } else {
      nodes_[previous].next = next;
    }
  }

  bool Contains(int value) const {
    return Find(heads_[BucketIndex(value)], value) != 0;
  }

 private:
  int BucketIndex(int value) const {
    auto hash = static_cast<unsigned long long>(value);
    hash = (hash ^ (hash >> cFirstShift)) * cFirstMultiplier;
    hash = (hash ^ (hash >> cSecondShift)) * cSecondMultiplier;
    hash ^= hash >> cThirdShift;
    return static_cast<int>(hash & (heads_.size() - 1));
  }

  int Find(int current, int value) const {
    while (current != 0 && nodes_[current].value != value) {
      current = nodes_[current].next;
    }
    return current;
  }

  std::vector<int> heads_;
  std::vector<Node> nodes_;
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int query_count;
  std::cin >> query_count;
  HashSet numbers(query_count);
  for (int query = 0; query < query_count; ++query) {
    char operation;
    int value;
    std::cin >> operation >> value;
    if (operation == '+') {
      numbers.Insert(value);
    } else if (operation == '-') {
      numbers.Erase(value);
    } else {
      std::cout << (numbers.Contains(value) ? "YES" : "NO") << '\n';
    }
  }
  return 0;
}
