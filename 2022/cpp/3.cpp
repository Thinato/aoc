
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

using std::string;
using std::vector;

int getPriority(char c) {
  int i = (int)c;
  if (i - 96 < 1) {
    return i - 38;
  }
  return i - 96;
}

int part1(vector<string> lines) {
  int total = 0;
  for (string line : lines) {
    int lsize = line.size();
    int half = lsize / 2;
    string first = line.substr(0, half);
    string second = line.substr(half);

    for (int i = 0; i < half; i++) {
      if (second.contains(first.at(i))) {
        total += getPriority(first.at(i));
        break;
      }
    }
  }

  return total;
}

int part2(vector<string> lines) {
  int total = 0;

  for (uint i = 0; i < lines.size(); i += 3) {
    for (char c : lines.at(i)) {
      if (lines.at(i + 1).contains(c) && lines.at(i + 2).contains(c)) {
        total += getPriority(c);
        break;
      }
    }
  }

  return total;
}

int main() {
  string line;
  vector<string> lines;

  while (std::getline(std::cin, line)) {
    lines.push_back(line);
  }

  std::cout << "part1: " << part1(lines) << "\n";
  std::cout << "part2: " << part2(lines) << "\n";
}
