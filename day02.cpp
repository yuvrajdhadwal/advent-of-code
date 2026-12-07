#include <algorithm>
#include <array>
#include <iostream>
#include <string>

int main() {
  std::string inputString;
  std::cin >> inputString;

  static constexpr std::array<char, 6> pattern{'r', 'o', 'y', 'g', 'b', 'v'};
  static constexpr std::size_t patternSize = 6;

  auto calcDistance = [](const std::string &program) -> std::size_t {
    std::size_t distance = 0;

    for (char c : program) {
      // Must go to next waypoint, even if currently at same waypoint
      if (pattern[distance % patternSize] == c) {
        ++distance;
      }
      // Traverse to next waypoint
      while (pattern[distance % patternSize] != c) {
        ++distance;
      }
    }

    return distance;
  };

  // Part 1:
  std::cout << "Total robot distance: " << calcDistance(inputString) << '\n';

  auto getDistance = [](char c) {
    if (c == 'o')
      return 1;
    if (c == 'y')
      return 2;
    if (c == 'g')
      return 3;
    if (c == 'b')
      return 4;
    if (c == 'v')
      return 5;
    if (c == 'r')
      return 6;
    return 0;
  };

  std::sort(inputString.begin(), inputString.end(),
            [&getDistance](char a, char b) {
              return getDistance(a) > getDistance(b);
            });

  // Part 2:
  std::cout << "Maximum robot distance: " << calcDistance(inputString) << '\n';

  return 0;
}
