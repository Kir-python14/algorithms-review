#include <iostream>
#include <vector>

struct Segment {
  long long left;
  long long right;
};

void Merge(std::vector<Segment>& a, std::vector<Segment>& temp, int left,
           int middle, int right) {
  int i = left;
  int j = middle;
  int pos = left;

  while (i < middle && j < right) {
    if (a[i].left <= a[j].left) {
      temp[pos] = a[i];
      ++i;
    } else {
      temp[pos] = a[j];
      ++j;
    }
    ++pos;
  }

  while (i < middle) {
    temp[pos] = a[i];
    ++pos;
    ++i;
  }

  while (j < right) {
    temp[pos] = a[j];
    ++pos;
    ++j;
  }

  for (int index = left; index < right; ++index) {
    a[index] = temp[index];
  }
}

void MergeSort(std::vector<Segment>& a, std::vector<Segment>& temp, int left,
               int right) {
  if (right - left <= 1) {
    return;
  }

  int middle = left + (right - left) / 2;
  MergeSort(a, temp, left, middle);
  MergeSort(a, temp, middle, right);
  Merge(a, temp, left, middle, right);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  int segment_count;
  std::cin >> segment_count;

  std::vector<Segment> segments(segment_count);
  std::vector<Segment> temp(segment_count);

  for (int index = 0; index < segment_count; ++index) {
    std::cin >> segments[index].left >> segments[index].right;
  }

  MergeSort(segments, temp, 0, segment_count);

  std::vector<Segment> result;
  Segment current = segments[0];

  for (int index = 1; index < segment_count; ++index) {
    if (segments[index].left <= current.right) {
      if (segments[index].right > current.right) {
        current.right = segments[index].right;
      }
    } else {
      result.push_back(current);
      current = segments[index];
    }
  }

  result.push_back(current);

  std::cout << result.size() << '\n';

  for (const Segment& segment : result) {
    std::cout << segment.left << ' ' << segment.right << '\n';
  }

  return 0;
}
