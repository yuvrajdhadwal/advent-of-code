#include <array>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

long long oct(long long val) {
  long long valCopy{val};
  std::vector<int> octal;
  int i{0};
  long long out{0};

  while (val > 0) {
    octal.push_back(val % 8);
    i++;
    val /= 8;
  }

  if (octal.size() > 4) {
    return valCopy;
  }

  for (int j = i - 1; j >= 0; --j) {
    out += octal[j];
    out *= 10;
  }

  return out / 10;
}

long long convert(long long prevValue, int oldValue, int newValue) {
  std::string val{std::to_string(prevValue)};
  for (int i{0}; i < val.size(); ++i) {
    if (val[i] == oldValue + 48) {
      val[i] = newValue + 48; // 48 is ascii value of '0'
    }
  }

  return std::stoll(val);
}

enum Buttons { OCT, A7, AB05, Times7, Divide3, AB19, Times6, BKSP, A1 };
std::array<Buttons, 9> buttons{OCT,  A7,     AB05, Times7, Divide3,
                               AB19, Times6, BKSP, A1};

long long compute(long long prevValue, Buttons button) {
  long long prevValueCopy{prevValue};
  if (button == OCT) {
    prevValue = oct(prevValue);
  } else if (button == A7) {
    prevValue = prevValue == 0 ? 7 : prevValue * 10 + 7;
  } else if (button == AB05) {
    prevValue = convert(prevValue, 0, 5);
  } else if (button == Times7) {
    prevValue = prevValue * 7;
  } else if (button == Divide3) {
    prevValue = prevValue / 3;
  } else if (button == AB19) {
    prevValue = convert(prevValue, 1, 9);
  } else if (button == Times6) {
    prevValue = prevValue * 6;
  } else if (button == BKSP) {
    prevValue = prevValue / 10;
  } else if (button == A1) {
    prevValue = prevValue == 0 ? 1 : prevValue * 10 + 1;
  }
  return prevValue <= 9999 ? prevValue : prevValueCopy;
}

void dfs(std::unordered_set<long long> &values, long long currValue) {
  if (values.count(currValue) == 1) {
    return;
  }

  values.insert(currValue);
  for (Buttons button : buttons) {
    long long newValue = compute(currValue, button);
    dfs(values, newValue);
  }
}

int main() {
  std::unordered_set<long long> values;
  dfs(values, 0);

  long long out{0};
  for (long long val : values) {
    out += val;
  }

  std::cout << "Sum of values: " << out << '\n';

  return 0;
}
