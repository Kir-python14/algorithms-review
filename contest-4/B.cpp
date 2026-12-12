#include <iostream>
#include <string>
#include <vector>

struct Node {
  long long key = 0;
  int left = 0;
  int right = 0;
  int parent = 0;
  int size = 0;
};

void UpdateSize(std::vector<Node>& tree, int vertex) {
  tree[vertex].size =
      tree[tree[vertex].left].size + tree[tree[vertex].right].size + 1;
}

void Rotate(std::vector<Node>& tree, int& root, int vertex) {
  int parent = tree[vertex].parent;
  int grandparent = tree[parent].parent;
  int middle;

  if (tree[parent].left == vertex) {
    middle = tree[vertex].right;
    tree[parent].left = middle;
    tree[vertex].right = parent;
  } else {
    middle = tree[vertex].left;
    tree[parent].right = middle;
    tree[vertex].left = parent;
  }

  if (middle != 0) {
    tree[middle].parent = parent;
  }
  tree[parent].parent = vertex;
  tree[vertex].parent = grandparent;

  if (grandparent == 0) {
    root = vertex;
  } else if (tree[grandparent].left == parent) {
    tree[grandparent].left = vertex;
  } else {
    tree[grandparent].right = vertex;
  }

  UpdateSize(tree, parent);
  UpdateSize(tree, vertex);
}

void Splay(std::vector<Node>& tree, int& root, int vertex) {
  while (tree[vertex].parent != 0) {
    int parent = tree[vertex].parent;
    int grandparent = tree[parent].parent;
    if (grandparent == 0) {
      Rotate(tree, root, vertex);
    } else {
      bool vertex_is_left = tree[parent].left == vertex;
      bool parent_is_left = tree[grandparent].left == parent;
      if (vertex_is_left == parent_is_left) {
        Rotate(tree, root, parent);
      } else {
        Rotate(tree, root, vertex);
      }
      Rotate(tree, root, vertex);
    }
  }
}

int Find(std::vector<Node>& tree, int& root, long long value) {
  int vertex = root;
  int last = 0;
  while (vertex != 0) {
    last = vertex;
    if (value == tree[vertex].key) {
      break;
    }
    vertex = value < tree[vertex].key ? tree[vertex].left : tree[vertex].right;
  }
  if (last != 0) {
    Splay(tree, root, last);
  }
  return vertex;
}

void Insert(std::vector<Node>& tree, int& root, long long value) {
  int vertex = root;
  int parent = 0;
  while (vertex != 0) {
    parent = vertex;
    if (value == tree[vertex].key) {
      Splay(tree, root, vertex);
      return;
    }
    vertex = value < tree[vertex].key ? tree[vertex].left : tree[vertex].right;
  }

  int new_vertex = static_cast<int>(tree.size());
  tree.push_back({value, 0, 0, parent, 1});
  if (parent == 0) {
    root = new_vertex;
  } else if (value < tree[parent].key) {
    tree[parent].left = new_vertex;
  } else {
    tree[parent].right = new_vertex;
  }
  Splay(tree, root, new_vertex);
}

void Erase(std::vector<Node>& tree, int& root, long long value) {
  if (Find(tree, root, value) == 0) {
    return;
  }

  int left_root = tree[root].left;
  int right_root = tree[root].right;
  tree[root] = {};
  if (left_root != 0) {
    tree[left_root].parent = 0;
  }
  if (right_root != 0) {
    tree[right_root].parent = 0;
  }

  if (left_root == 0) {
    root = right_root;
    return;
  }

  root = left_root;
  int maximum = root;
  while (tree[maximum].right != 0) {
    maximum = tree[maximum].right;
  }
  Splay(tree, root, maximum);
  tree[root].right = right_root;
  if (right_root != 0) {
    tree[right_root].parent = root;
  }
  UpdateSize(tree, root);
}

int Neighbor(std::vector<Node>& tree, int& root, long long value,
             bool find_next) {
  int vertex = root;
  int last = 0;
  int answer = 0;
  while (vertex != 0) {
    last = vertex;
    bool suitable =
        find_next ? tree[vertex].key > value : tree[vertex].key < value;
    if (suitable) {
      answer = vertex;
      vertex = find_next ? tree[vertex].left : tree[vertex].right;
    } else {
      vertex = find_next ? tree[vertex].right : tree[vertex].left;
    }
  }
  if (last != 0) {
    Splay(tree, root, last);
  }
  return answer;
}

int Kth(std::vector<Node>& tree, int& root, long long rank) {
  if (rank < 0 || rank >= tree[root].size) {
    return 0;
  }

  int vertex = root;
  while (vertex != 0) {
    int left_size = tree[tree[vertex].left].size;
    if (rank == left_size) {
      Splay(tree, root, vertex);
      return vertex;
    }
    if (rank < left_size) {
      vertex = tree[vertex].left;
    } else {
      rank -= left_size + 1;
      vertex = tree[vertex].right;
    }
  }
  return 0;
}

void PrintAnswer(const std::vector<Node>& tree, int vertex) {
  if (vertex == 0) {
    std::cout << "none\n";
  } else {
    std::cout << tree[vertex].key << '\n';
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout.tie(nullptr);

  std::vector<Node> tree(1);
  int root = 0;
  std::string operation;
  long long value;

  while (std::cin >> operation >> value) {
    if (operation == "insert") {
      Insert(tree, root, value);
    } else if (operation == "delete") {
      Erase(tree, root, value);
    } else if (operation == "exists") {
      bool exists = Find(tree, root, value) != 0;
      std::cout << (exists ? "true" : "false") << '\n';
    } else if (operation == "next" || operation == "prev") {
      int answer = Neighbor(tree, root, value, operation == "next");
      PrintAnswer(tree, answer);
    } else if (operation == "kth") {
      int answer = Kth(tree, root, value);
      PrintAnswer(tree, answer);
    }
  }

  return 0;
}
