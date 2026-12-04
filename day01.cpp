#include <algorithm>
#include <functional>
#include <iostream>
#include <unordered_map>
#include <utility>
#include <vector>

long long topThreeNumsProduct(auto &freqVector, auto comparator) {

  std::nth_element(freqVector.begin(), freqVector.begin() + 2, freqVector.end(),
                   [comparator](const auto &a, const auto &b) {
                     return comparator(a.second, b.second);
                   });

  return freqVector[0].first * freqVector[1].first * freqVector[2].first;
}

auto main() -> int {
  std::unordered_map<long long, long long> freqMap;
  long long x;
  while (std::cin >> x) {
    ++freqMap[x];
  }

  std::vector<std::pair<long long, long long>> freqVector(freqMap.begin(),
                                                          freqMap.end());

  std::cout << "Top 3 Frequent IDs Product: "
            << topThreeNumsProduct(freqVector, std::greater<long long>())
            << '\n';
  std::cout << "Top 3 Infrequent IDs Product: "
            << topThreeNumsProduct(freqVector, std::less<long long>()) << '\n';

  return 0;
}
