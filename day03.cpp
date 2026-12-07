#include <algorithm>
#include <array>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

std::size_t countSquares(const std::vector<std::string> &input, std::size_t i,
                         std::size_t j) {
  std::size_t squareCount = 0;

  for (std::size_t k = 1; i + k < input.size() && j + k < input[0].size();
       ++k) {
    if (input[i][j + k] == '#' && input[i + k][j] == '#' &&
        input[i + k][j + k] == '#') {
      ++squareCount;
    }
  }

  return squareCount;
}

struct Coordinate {
  std::size_t x;
  std::size_t y;

  bool operator==(const Coordinate &a) const = default;
};

struct CoordinateHash {
  std::size_t operator()(const Coordinate &coord) const {
    return static_cast<std::size_t>(coord.x) << 32 | coord.y;
  }
};

int main() {
  std::vector<std::string> input;
  std::string str;
  while (std::cin >> str) {
    input.push_back(str);
  }

  long long squareCount = 0;
  std::unordered_set<Coordinate, CoordinateHash> trees;

  for (std::size_t i = 0; i < input.size(); ++i) {
    for (std::size_t j = 0; j < input[0].size(); ++j) {
      if (input[i][j] == '#') {
        squareCount += countSquares(input, i, j);
        trees.insert({j, i});
      }
    }
  }

  std::cout << "Square Count: " << squareCount << '\n';

  std::unordered_set<std::string> squares;

  for (auto topLeftIterator{trees.begin()}; topLeftIterator != trees.end();
       ++topLeftIterator) {
    for (auto topRightIterator{topLeftIterator};
         topRightIterator != trees.end(); ++topRightIterator) {
      const auto topLeft{*topLeftIterator};
      const auto topRight{*topRightIterator};

      if (topLeft == topRight) {
        continue;
      }

      long long deltaX{static_cast<long long>(topRight.x) -
                       static_cast<long long>(topLeft.x)};
      long long deltaY{static_cast<long long>(topRight.y) -
                       static_cast<long long>(topLeft.y)};

      const Coordinate possibleBottomRight{topRight.x - deltaY,
                                           topRight.y + deltaX};
      const Coordinate possibleBottomLeft{possibleBottomRight.x - deltaX,
                                          possibleBottomRight.y - deltaY};

      if (trees.count(possibleBottomLeft) == 1 &&
          trees.count(possibleBottomRight) == 1) {
        std::array<Coordinate, 4> square{topLeft, topRight, possibleBottomLeft,
                                         possibleBottomRight};

        std::sort(square.begin(), square.end(),
                  [](const auto &a, const auto &b) {
                    if (a.x == b.x) {
                      return a.y < b.y;
                    }
                    return a.x < b.x;
                  });

        std::string squareString{};
        for (Coordinate &coord : square) {
          squareString += std::to_string(coord.x) + std::to_string(coord.y);
        }

        squares.insert(squareString);
      }
    }
  }

  std::cout << "Rotated Square Count: " << squares.size() << '\n';

  return 0;
}
