#include <deque>
#include <iostream>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Node {
  long long key;
  std::vector<Node *> edges;

  Node(long long key) : key{key} {}
};

void parseConnection(std::unordered_map<long long, Node *> &nodes,
                     std::vector<std::unique_ptr<Node>> &ownership,
                     std::string connection) {
  int i = 0;
  while (std::isalnum(connection[i])) {
    ++i;
  }

  long long key = std::stoll(connection.substr(0, i));
  if (nodes.count(key) == 0) {
    ownership.push_back(std::make_unique<Node>(key));
    nodes[key] = ownership.back().get();
  }

  ++i;

  while (i < connection.size()) {
    int start = i;
    while (std::isalnum(connection[i])) {
      ++i;
    }

    long long neighborKey = std::stoll(connection.substr(start, i - start));
    if (nodes.count(neighborKey) == 0) {
      ownership.push_back(std::make_unique<Node>(neighborKey));
      nodes[neighborKey] = ownership.back().get();
    }

    nodes[key]->edges.push_back(nodes[neighborKey]);
    nodes[neighborKey]->edges.push_back(nodes[key]);
    ++i;
  }
}

int main() {
  std::string connection;
  std::vector<std::unique_ptr<Node>> ownership;
  std::unordered_map<long long, Node *> nodes;
  while (std::cin >> connection) {
    parseConnection(nodes, ownership, connection);
  }

  std::deque<std::pair<long long, char>> queue;
  int i{0};
  for (auto &[key, node] : nodes) {
    if (node->edges.size() == 2) {
      queue.push_back({key, 'a' + i});
      ++i;
    }
  }

  std::unordered_map<long long, std::string> visited;

  while (!queue.empty()) {
    auto &[key, corner] = queue.front();
    queue.pop_front();

    if (visited[key].find(corner) == std::string::npos) {
      visited[key] += corner;
    } else {
      continue;
    }

    if (visited[key].size() == 4) {
      std::cout << visited[key] << '\n';
      std::cout << "Middle of Grid: " << key << '\n';
      break;
    }

    for (auto node : nodes[key]->edges) {
      std::string &neighborVisited = visited[node->key];
      if (neighborVisited.find(corner) == std::string::npos) {
        queue.push_back({node->key, corner});
      }
    }
  }

  return 0;
}
