#include <Eigen/Dense>

#include <array>
#include <deque>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

struct Node {
  long long key;
  std::vector<Node *> edges;

  Node(long long key) : key{key} {}
};

struct CoordNode {
  long long key;

  std::optional<long long> diagonalOne;
  std::optional<long long> diagonalTwo;

  long long x;
  long long y;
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
  std::deque<std::array<long long, 3>> diagonalBFSQueue;
  int i{0};
  for (auto &[key, node] : nodes) {
    if (node->edges.size() == 2) {
      if (i == 0) {
        diagonalBFSQueue.push_back({key, 0, 0});
      }

      queue.push_back({key, 'a' + i});
      ++i;
    }
  }

  std::unordered_map<long long, std::string> visited;

  while (!queue.empty()) {
    auto [key, corner] = queue.front();
    queue.pop_front();

    if (visited[key].find(corner) == std::string::npos) {
      visited[key] += corner;
    } else {
      continue;
    }

    if (visited[key].size() == 4) {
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

  std::unordered_map<long long, CoordNode> rigidNodes;
  long long firstDiagonalKey = diagonalBFSQueue.front()[0];
  bool hasSecondBFSStarted{false};
  while (!diagonalBFSQueue.empty()) {
    auto [key, corner, distance] = diagonalBFSQueue.front();
    diagonalBFSQueue.pop_front();

    auto &rigidNode = rigidNodes[key];

    if (corner == 0) {
      if (rigidNode.diagonalOne.has_value()) {
        continue;
      }

      rigidNode.diagonalOne = distance;
    } else {
      if (rigidNode.diagonalTwo.has_value()) {
        continue;
      }

      rigidNode.diagonalTwo = distance;
    }

    if (nodes[key]->edges.size() == 2 && !hasSecondBFSStarted &&
        key != firstDiagonalKey) {
      diagonalBFSQueue.push_back({key, 1, 0});
      hasSecondBFSStarted = true;
    }

    for (auto node : nodes[key]->edges) {
      auto &neighbor = rigidNodes[node->key];
      if (corner == 0) {
        if (neighbor.diagonalOne.has_value()) {
          continue;
        }

        diagonalBFSQueue.push_back({node->key, corner, distance + 1});
      } else {
        if (neighbor.diagonalTwo.has_value()) {
          continue;
        }

        diagonalBFSQueue.push_back({node->key, corner, distance + 1});
      }
    }
  }

  for (auto &[key, structNode] : rigidNodes) {
    structNode.x =
        (2 + structNode.diagonalOne.value() - structNode.diagonalTwo.value()) /
        2;
    structNode.y = structNode.diagonalOne.value() - structNode.x;
  }

  Eigen::Matrix3d V;
  V << rigidNodes[1].x, rigidNodes[2].x, rigidNodes[3].x,
       rigidNodes[1].y, rigidNodes[2].y, rigidNodes[3].y,
       1.0,             1.0,             1.0;

  Eigen::Matrix3d W;
  W << 47.0, 29.0, 56.0,
       30.0, 59.0, 35.0,
       1.0,  1.0,  1.0;
  
  Eigen::Matrix3d A = W * V.inverse();

  Eigen::Vector3d p(rigidNodes[2026].x, rigidNodes[2026].y, 1.0);
  Eigen::Vector3d goal = A * p;

  std::cout << "Light 2026 is at Coordinate (" << goal.x() << ", " << goal.y()
            << ")\n";

  return 0;
}
