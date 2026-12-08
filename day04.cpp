#include <iostream>
#include <string>

bool checkPattern(std::string_view barcode, std::string pattern) {
  if (pattern == "" && barcode != "")
    return false;

  int i{0};

  while (i < barcode.size()) {
    int j{0};
    while (j < pattern.size() && i + j < barcode.size()) {
      if (pattern[j] == '?' && barcode[i + j] != '?') {
        pattern[j] = barcode[i + j];
      }
      if (barcode[i + j] != '?' && barcode[i + j] != pattern[j])
        return false;
      ++j;
    }
    i += j;
  }

  return true;
}

std::size_t calculatePatternLength(std::string_view barcode) {
  for (std::size_t patternSize{0}; patternSize < barcode.size();
       ++patternSize) {
    std::string pattern{barcode.substr(0, patternSize)};
    if (checkPattern(barcode, pattern)) {
      return patternSize;
    }
  }
  return -1;
}

int main() {
  std::string barcode;
  std::size_t totalPatternLength{0};
  std::string longBarcode;
  while (std::cin >> barcode) {
    totalPatternLength += calculatePatternLength(barcode);
    longBarcode += barcode;
  }

  std::cout << "Total Pattern Length: " << totalPatternLength << '\n';

  std::cout << "Total Long Barcode Pattern Length: "
            << calculatePatternLength(longBarcode) << '\n';
  return 0;
}
